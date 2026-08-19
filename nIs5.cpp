#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <thread>
#include <utility>
#include <vector>

using namespace std;

static atomic<bool> g_displayRunning{false};
static atomic<uint64_t> g_displaySteps{0};

static void displayThreadFunc()
{
    while (g_displayRunning.load(memory_order_relaxed))
    {
        this_thread::sleep_for(chrono::milliseconds(500));
        uint64_t steps = g_displaySteps.load(memory_order_relaxed);
        cerr << "\033[2K\rNodes explored: " << steps << flush;
    }
}

// ============================================================================
// Graceful Labeling Solver for the Crown Graph P(5)
//
// Graph:
//
//   a -- b_i -- c_j -- d,   i != j
//
// Vertices:
//
//   0       = a
//   1..5    = b_1..b_5
//   6..10   = c_1..c_5
//   11      = d
//
// Number of edges:
//
//   m = n^2 + n = 30
//
// Therefore:
//
//   labels       = 0..30
//   differences  = 1..30
//
// Fixed:
//
//   a  = 0
//   b5 = 30
//
// Symmetry breaking:
//
//   b1 < b2 < ... < b4
//
// ============================================================================
// OPTIMIZATIONS
// ============================================================================
//
// 1. BITMASK DOMAINS
//
//    There are only 31 possible labels:
//
//       0,1,...,30
//
//    Therefore one uint64_t is enough.
//
//    Bit k == 1  <=>  label k is present.
//
//    This is used for:
//
//       used labels
//       used differences
//       vertex domains
//       remaining DFS candidates
//       root-level progress
//
//    Candidate iteration uses:
//
//       ctz()
//       mask &= mask - 1
//
//    instead of scanning 0..30 every time.
//
// 2. MRV
//
//    At every decision point the unassigned vertex with the smallest legal
//    domain is selected.
//
// 3. FORWARD CHECKING
//
//    After assigning a vertex, only vertices whose domains could have changed
//    are checked.
//
// 4. SYMMETRY BREAKING
//
//    Because (b_i,c_i) pairs are interchangeable for i=1..4:
//
//       b1 < b2 < ... < b4
//
//    loses no essentially different solution.
//
// 5. ITERATIVE DFS
//
//    The complete DFS state is stored explicitly in a vector<Frame>.
//    Therefore it can be serialized and resumed exactly.
//
// 6. CHECKPOINTING
//
//    A timer thread only raises an atomic "save requested" flag.
//
//    The solver thread performs the actual save at a safe point. This avoids
//    concurrent access to lab, masks, and DFS frames.
//
// 7. PROGRESS
//
//    The primary progress metric is:
//
//       completed root candidates / initial root domain size
//
//    This is much more informative than a raw node count.
//
// 8. FUTURE PARALLELIZATION
//
//    SolverState contains all mutable search state. A future implementation
//    can clone SolverState at a root/subtree split and let independent worker
//    threads process those states.
//
// ============================================================================
//
// Recommended build:
//
//   g++ -O3 -march=native -std=c++17 -pthread solver.cpp -o solver
//
// ============================================================================

static constexpr int n = 5;
static constexpr int m = n * n + n;       // 30
static constexpr int V = 2 * n + 2;       // 12
static constexpr int LABEL_COUNT = m + 1; // 31

using Bitmask = uint64_t;

static_assert(
    LABEL_COUNT <= 64,
    "The uint64_t bitmask optimization requires at most 64 labels."
);

// Bits 0..30 are valid.
static constexpr Bitmask ALL_LABELS =
    (Bitmask(1) << LABEL_COUNT) - 1ULL;

// Difference 0 is never legal.
// Valid difference bits are 1..30.
static constexpr Bitmask ALL_DIFFS =
    ALL_LABELS & ~Bitmask(1);

// ============================================================================
// CHECKPOINT CONSTANTS
// ============================================================================

static constexpr uint32_t CHECKPOINT_MAGIC = 0x4E435348U;
static constexpr uint32_t CHECKPOINT_VERSION = 2U;

static constexpr const char* CHECKPOINT_FILE = "checkpoint.dat";
static constexpr const char* CHECKPOINT_TEMP = "checkpoint.dat.tmp";

static constexpr auto CHECKPOINT_PERIOD =
    chrono::minutes(30);

// ============================================================================
// DFS FRAME
// ============================================================================

struct Frame
{
    int32_t v = -1;

    // Domain calculated when this frame was created.
    Bitmask domainMask = 0;

    // Candidates that have not yet been attempted.
    Bitmask remainingMask = 0;

    // Currently assigned value for this frame.
    //
    // -1 means this frame currently has no active assignment.
    int32_t assignedValue = -1;

    // Differences introduced by assignedValue.
    Bitmask setDiffMask = 0;
};

// ============================================================================
// SOLVER STATE
// ============================================================================
//
// All mutable search information lives here.
//
// This is deliberately separated from the checkpoint timer. That separation
// makes future subtree parallelization much easier.
//
// ============================================================================

struct SolverState
{
    // Graph.
    vector<vector<int>> adj;

    // Vertex names.
    vector<string> name;

    // Current partial labeling.
    //
    // -1 = unassigned
    vector<int> lab;

    // Explicit iterative DFS stack.
    vector<Frame> stack;

    // Bit k == 1 means label k is already used.
    Bitmask usedValMask = 0;

    // Bit d == 1 means difference d is already used.
    Bitmask usedDiffMask = 0;

    // Diagnostic search-step counter.
    //
    // This is NOT used as the main progress indicator.
    uint64_t searchSteps = 0;

    // Root-level progress information.
    int rootVertex = -1;

    // Domain of the first/root decision, frozen at the beginning of search.
    Bitmask rootInitialDomain = 0;

    // Number of root candidates whose complete subtrees have been proven
    // impossible.
    uint64_t rootValuesCompleted = 0;

    // ------------------------------------------------------------------------
    // Precomputed ordering masks.
    //
    // gtMask[x] = labels strictly greater than x.
    // ltMask[x] = labels strictly less than x.
    // ------------------------------------------------------------------------

    array<Bitmask, LABEL_COUNT> gtMask{};
    array<Bitmask, LABEL_COUNT> ltMask{};

    // ========================================================================
    // GRAPH CONSTRUCTION
    // ========================================================================

    void buildGraph()
    {
        adj.assign(V, {});

        // a -- b_i
        for (int i = 1; i <= n; ++i)
        {
            adj[0].push_back(i);
            adj[i].push_back(0);
        }

        // b_i -- c_j for i != j
        for (int i = 1; i <= n; ++i)
        {
            for (int j = 1; j <= n; ++j)
            {
                if (i == j)
                    continue;

                int c = n + j;

                adj[i].push_back(c);
                adj[c].push_back(i);
            }
        }

        // c_j -- d
        for (int j = 1; j <= n; ++j)
        {
            int c = n + j;
            int d = 2 * n + 1;

            adj[c].push_back(d);
            adj[d].push_back(c);
        }
    }

    // ========================================================================
    // NAMES
    // ========================================================================

    void initNames()
    {
        name.assign(V, "");

        name[0] = "a";

        for (int i = 1; i <= n; ++i)
            name[i] = "b" + to_string(i);

        for (int j = 1; j <= n; ++j)
            name[n + j] = "c" + to_string(j);

        name[2 * n + 1] = "d";
    }

    // ========================================================================
    // PRECOMPUTED ORDER MASKS
    // ========================================================================

    void initOrderMasks()
    {
        for (int x = 0; x < LABEL_COUNT; ++x)
        {
            // labels < x
            Bitmask lower =
                (x == 0)
                    ? 0ULL
                    : ((Bitmask(1) << x) - 1ULL);

            // labels <= x
            Bitmask through =
                (Bitmask(1) << (x + 1)) - 1ULL;

            // labels > x
            Bitmask upper =
                ALL_LABELS & ~through;

            ltMask[x] = lower;
            gtMask[x] = upper;
        }
    }

    // ========================================================================
    // FRESH INITIAL STATE
    // ========================================================================

    void initializeFresh()
    {
        lab.assign(V, -1);

        stack.clear();

        usedValMask = 0;
        usedDiffMask = 0;

        searchSteps = 0;

        rootVertex = -1;
        rootInitialDomain = 0;
        rootValuesCompleted = 0;

        // Fixed anchors.
        lab[0] = 0;
        lab[5] = m;

        usedValMask =
            (Bitmask(1) << 0) |
            (Bitmask(1) << m);
    }

    // ========================================================================
    // BASIC BIT OPERATIONS
    // ========================================================================

    static int ctz(Bitmask x)
    {
        return __builtin_ctzll(x);
    }

    static int popcount(Bitmask x)
    {
        return __builtin_popcountll(x);
    }

    // ========================================================================
    // SYMMETRY GROUP
    // ========================================================================

    static bool inOrderGroup(int v)
    {
        // b1..b4
        return v >= 1 && v <= n - 1;
    }

    // ========================================================================
    // ORDERING BOUNDS
    // ========================================================================
    //
    // For b_i:
    //
    //   max(b_1,...,b_{i-1}) < b_i < min(b_{i+1},...,b_4)
    //
    // Only currently assigned siblings matter.
    //
    // ========================================================================

    void orderBounds(
        int v,
        int& lo,
        int& hi
    ) const
    {
        lo = -1;
        hi = m + 1;

        if (!inOrderGroup(v))
            return;

        for (int k = 1; k <= n - 1; ++k)
        {
            if (k == v)
                continue;

            if (lab[k] == -1)
                continue;

            if (k < v)
                lo = max(lo, lab[k]);
            else
                hi = min(hi, lab[k]);
        }
    }

    // ========================================================================
    // SINGLE-VALUE LEGALITY
    // ========================================================================
    //
    // This is deliberately separate from computeDomain().
    //
    // A Frame's original domain can become stale because deeper assignments
    // can introduce new used values/differences or tighten b-order bounds.
    //
    // Therefore every candidate is revalidated immediately before assignment.
    //
    // ========================================================================

    bool isValueLegal(
        int v,
        int val
    ) const
    {
        if (val < 0 || val > m)
            return false;

        // Label must be unused.
        Bitmask valueBit = Bitmask(1) << val;

        if (usedValMask & valueBit)
            return false;

        // Symmetry-breaking order constraints.
        if (inOrderGroup(v))
        {
            int lo;
            int hi;

            orderBounds(v, lo, hi);

            if (val <= lo || val >= hi)
                return false;
        }

        // Check differences against already assigned neighbors.
        //
        // localDiffMask detects two edges incident to v producing the same
        // difference. That difference would appear twice in the final graph.
        Bitmask localDiffMask = 0;

        for (int w : adj[v])
        {
            if (lab[w] == -1)
                continue;

            int d = abs(val - lab[w]);

            if (d < 1 || d > m)
                return false;

            Bitmask diffBit = Bitmask(1) << d;

            // Difference already used elsewhere.
            if (usedDiffMask & diffBit)
                return false;

            // Two edges from v would have the same difference.
            if (localDiffMask & diffBit)
                return false;

            localDiffMask |= diffBit;
        }

        return true;
    }

    // ========================================================================
    // COMPUTE DOMAIN
    // ========================================================================
    //
    // The important optimization is that we NEVER do:
    //
    //     for (val = 0; val <= 30; ++val)
    //
    // to enumerate the domain.
    //
    // Instead:
    //
    //     candidates = ALL_LABELS & ~usedValMask
    //
    // followed by bitmask restrictions.
    //
    // Individual candidates are then extracted using ctz().
    //
    // ========================================================================

    Bitmask computeDomain(
        int v,
        bool stopAtFirst = false
    ) const
    {
        if (lab[v] != -1)
            return 0;

        // Start with every currently unused label.
        Bitmask candidates =
            ALL_LABELS & ~usedValMask;

        // Apply b-order restrictions using pure bit operations.
        if (inOrderGroup(v))
        {
            int lo;
            int hi;

            orderBounds(v, lo, hi);

            if (lo >= 0)
                candidates &= gtMask[lo];

            if (hi <= m)
                candidates &= ltMask[hi];
        }

        Bitmask result = 0;

        // Enumerate ONLY set bits.
        while (candidates)
        {
            int val = ctz(candidates);

            // Remove lowest set bit.
            candidates &= candidates - 1ULL;

            if (isValueLegal(v, val))
            {
                result |= Bitmask(1) << val;

                if (stopAtFirst)
                    return result;
            }
        }

        return result;
    }

    // ========================================================================
    // DIFFERENCES INTRODUCED BY AN ASSIGNMENT
    // ========================================================================

    Bitmask differencesForAssignment(
        int v,
        int val
    ) const
    {
        Bitmask diffs = 0;

        for (int w : adj[v])
        {
            if (lab[w] == -1)
                continue;

            int d = abs(val - lab[w]);

            diffs |= Bitmask(1) << d;
        }

        return diffs;
    }

    // ========================================================================
    // AFFECTED VERTICES FOR FORWARD CHECKING
    // ========================================================================

    vector<int> affectedVertices(int v) const
    {
        vector<int> result;

        result.reserve(adj[v].size() + n);

        // Graph neighbors.
        for (int w : adj[v])
        {
            if (lab[w] == -1)
                result.push_back(w);
        }

        // b-order siblings.
        if (inOrderGroup(v))
        {
            for (int k = 1; k <= n - 1; ++k)
            {
                if (k == v)
                    continue;

                if (lab[k] == -1)
                    result.push_back(k);
            }
        }

        sort(result.begin(), result.end());

        result.erase(
            unique(result.begin(), result.end()),
            result.end()
        );

        return result;
    }

    // ========================================================================
    // FORWARD CHECKING
    // ========================================================================

    bool forwardCheck(int v) const
    {
        for (int w : affectedVertices(v))
        {
            if (computeDomain(w, true) == 0)
                return false;
        }

        return true;
    }

    // ========================================================================
    // MRV VARIABLE SELECTION
    // ========================================================================

    bool selectMRV(
        int& bestV,
        Bitmask& bestDomain
    ) const
    {
        bestV = -1;
        bestDomain = 0;

        int bestSize = numeric_limits<int>::max();
        int bestDegree = -1;

        for (int v = 0; v < V; ++v)
        {
            if (lab[v] != -1)
                continue;

            Bitmask domain = computeDomain(v);

            int size = popcount(domain);

            // Immediate contradiction.
            if (size == 0)
            {
                bestV = v;
                bestDomain = 0;
                return false;
            }

            int degree =
                static_cast<int>(adj[v].size());

            // MRV first.
            //
            // If tied, choose the higher-degree vertex because it generally
            // constrains more of the remaining search tree.
            if (
                size < bestSize ||
                (
                    size == bestSize &&
                    degree > bestDegree
                )
            )
            {
                bestSize = size;
                bestDegree = degree;
                bestV = v;
                bestDomain = domain;
            }
        }

        return true;
    }

    // ========================================================================
    // COMPLETION TEST
    // ========================================================================

    bool complete() const
    {
        for (int v = 0; v < V; ++v)
        {
            if (lab[v] == -1)
                return false;
        }

        return true;
    }

    // ========================================================================
    // ASSIGN FRAME
    // ========================================================================

    void assignFrame(
        Frame& frame,
        int val
    )
    {
        Bitmask diffMask =
            differencesForAssignment(
                frame.v,
                val
            );

        lab[frame.v] = val;

        usedValMask |=
            Bitmask(1) << val;

        usedDiffMask |= diffMask;

        frame.assignedValue = val;
        frame.setDiffMask = diffMask;
    }

    // ========================================================================
    // UNDO FRAME ASSIGNMENT
    // ========================================================================

    void undoFrameAssignment(Frame& frame)
    {
        if (frame.assignedValue == -1)
            return;

        int val = frame.assignedValue;

        lab[frame.v] = -1;

        usedValMask &=
            ~(Bitmask(1) << val);

        usedDiffMask &=
            ~frame.setDiffMask;

        frame.assignedValue = -1;
        frame.setDiffMask = 0;
    }

    // ========================================================================
    // POP EXHAUSTED FRAME
    // ========================================================================

    void popExhaustedFrame()
    {
        Frame& frame = stack.back();

        undoFrameAssignment(frame);

        stack.pop_back();
    }

    // ========================================================================
    // ROOT PROGRESS
    // ========================================================================

    double rootProgressPercent() const
    {
        int total =
            popcount(rootInitialDomain);

        if (total <= 0)
            return 0.0;

        double progress =
            100.0 *
            static_cast<double>(rootValuesCompleted) /
            static_cast<double>(total);

        return min(100.0, progress);
    }

    // ========================================================================
    // PARTIAL CONSISTENCY CHECK
    // ========================================================================

    bool checkPartialConsistency(
        bool verbose = true
    ) const
    {
        Bitmask valueMask = 0;
        Bitmask diffMask = 0;

        // --------------------------------------------------------------------
        // Vertex labels
        // --------------------------------------------------------------------

        for (int v = 0; v < V; ++v)
        {
            if (lab[v] == -1)
                continue;

            if (
                lab[v] < 0 ||
                lab[v] > m
            )
            {
                if (verbose)
                {
                    cerr
                        << "  ! "
                        << name[v]
                        << " = "
                        << lab[v]
                        << " is outside [0,"
                        << m
                        << "]\n";
                }

                return false;
            }

            Bitmask bit =
                Bitmask(1) << lab[v];

            if (valueMask & bit)
            {
                if (verbose)
                {
                    cerr
                        << "  ! label "
                        << lab[v]
                        << " is used more than once\n";
                }

                return false;
            }

            valueMask |= bit;
        }

        // --------------------------------------------------------------------
        // Already assigned edge differences
        // --------------------------------------------------------------------

        for (int u = 0; u < V; ++u)
        {
            for (int w : adj[u])
            {
                if (u >= w)
                    continue;

                if (
                    lab[u] == -1 ||
                    lab[w] == -1
                )
                    continue;

                int d =
                    abs(lab[u] - lab[w]);

                if (d < 1 || d > m)
                {
                    if (verbose)
                    {
                        cerr
                            << "  ! edge "
                            << name[u]
                            << "-"
                            << name[w]
                            << " has invalid difference "
                            << d
                            << "\n";
                    }

                    return false;
                }

                Bitmask bit =
                    Bitmask(1) << d;

                if (diffMask & bit)
                {
                    if (verbose)
                    {
                        cerr
                            << "  ! difference "
                            << d
                            << " is repeated\n";
                    }

                    return false;
                }

                diffMask |= bit;
            }
        }

        // --------------------------------------------------------------------
        // Symmetry-breaking ordering
        // --------------------------------------------------------------------

        int previous = -1;

        for (int k = 1; k <= n - 1; ++k)
        {
            if (lab[k] == -1)
                continue;

            if (lab[k] <= previous)
            {
                if (verbose)
                {
                    cerr
                        << "  ! b1 < b2 < ... < b4 violated at b"
                        << k
                        << "\n";
                }

                return false;
            }

            previous = lab[k];
        }

        return true;
    }

    // ========================================================================
    // FINAL VERIFICATION
    // ========================================================================

    bool verifySolution() const
    {
        if (!complete())
            return false;

        if (!checkPartialConsistency(false))
            return false;

        Bitmask valueMask = 0;
        Bitmask diffMask = 0;

        int edgeCount = 0;

        // Every vertex must have a unique label.
        for (int v = 0; v < V; ++v)
        {
            Bitmask bit =
                Bitmask(1) << lab[v];

            if (valueMask & bit)
                return false;

            valueMask |= bit;
        }

        // Every edge must have a unique difference.
        for (int u = 0; u < V; ++u)
        {
            for (int w : adj[u])
            {
                if (u >= w)
                    continue;

                ++edgeCount;

                int d =
                    abs(lab[u] - lab[w]);

                if (d < 1 || d > m)
                    return false;

                Bitmask bit =
                    Bitmask(1) << d;

                if (diffMask & bit)
                    return false;

                diffMask |= bit;
            }
        }

        // P(5) has exactly 30 edges and therefore must realize every
        // difference 1..30 exactly once.
        if (edgeCount != m)
            return false;

        if (diffMask != ALL_DIFFS)
            return false;

        // Symmetry-breaking condition.
        for (int k = 2; k <= n - 1; ++k)
        {
            if (lab[k] <= lab[k - 1])
                return false;
        }

        return true;
    }
};

// ============================================================================
// CHECKPOINT TIMER
// ============================================================================
//
// The timer thread DOES NOT serialize SolverState.
//
// It only sets requested=true.
//
// The solver thread later observes the flag and saves the state at a safe
// point between search operations.
//
// ============================================================================

class CheckpointManager
{
public:

    atomic<bool> running{false};
    atomic<bool> requested{false};

    thread timerThread;

    void start()
    {
        running = true;
        requested = false;

        timerThread =
            thread(
                [this]()
                {
                    timerLoop();
                }
            );
    }

    void stop()
    {
        running = false;

        if (timerThread.joinable())
            timerThread.join();
    }

    bool consumeRequest()
    {
        return requested.exchange(false);
    }

private:

    void timerLoop()
    {
        auto last =
            chrono::steady_clock::now();

        while (running)
        {
            this_thread::sleep_for(
                chrono::seconds(1)
            );

            if (!running)
                break;

            auto now =
                chrono::steady_clock::now();

            if (
                now - last >=
                CHECKPOINT_PERIOD
            )
            {
                requested = true;

                last = now;
            }
        }
    }
};

// ============================================================================
// BINARY IO HELPERS
// ============================================================================

static bool writeBytes(
    ofstream& out,
    const void* data,
    size_t size
)
{
    out.write(
        reinterpret_cast<const char*>(data),
        static_cast<streamsize>(size)
    );

    return static_cast<bool>(out);
}

static bool readBytes(
    ifstream& in,
    void* data,
    size_t size
)
{
    in.read(
        reinterpret_cast<char*>(data),
        static_cast<streamsize>(size)
    );

    return static_cast<bool>(in);
}

static bool writeU32(
    ofstream& out,
    uint32_t x
)
{
    return writeBytes(
        out,
        &x,
        sizeof(x)
    );
}

static bool writeI32(
    ofstream& out,
    int32_t x
)
{
    return writeBytes(
        out,
        &x,
        sizeof(x)
    );
}

static bool writeU64(
    ofstream& out,
    uint64_t x
)
{
    return writeBytes(
        out,
        &x,
        sizeof(x)
    );
}

static bool readU32(
    ifstream& in,
    uint32_t& x
)
{
    return readBytes(
        in,
        &x,
        sizeof(x)
    );
}

static bool readI32(
    ifstream& in,
    int32_t& x
)
{
    return readBytes(
        in,
        &x,
        sizeof(x)
    );
}

static bool readU64(
    ifstream& in,
    uint64_t& x
)
{
    return readBytes(
        in,
        &x,
        sizeof(x)
    );
}

// Forward declaration.
static bool validateLoadedState(
    const SolverState& state
);

// ============================================================================
// SAVE CHECKPOINT
// ============================================================================

static bool saveCheckpoint(
    const SolverState& state
)
{
    ofstream out(
        CHECKPOINT_TEMP,
        ios::binary | ios::trunc
    );

    if (!out)
    {
        cerr
            << "[Checkpoint] ERROR: cannot open temporary file.\n";

        return false;
    }

    bool ok = true;

    // ------------------------------------------------------------------------
    // Header
    // ------------------------------------------------------------------------

    ok &= writeU32(
        out,
        CHECKPOINT_MAGIC
    );

    ok &= writeU32(
        out,
        CHECKPOINT_VERSION
    );

    ok &= writeU32(
        out,
        static_cast<uint32_t>(n)
    );

    ok &= writeU32(
        out,
        static_cast<uint32_t>(m)
    );

    ok &= writeU32(
        out,
        static_cast<uint32_t>(V)
    );

    // ------------------------------------------------------------------------
    // Labels
    // ------------------------------------------------------------------------

    ok &= writeU32(
        out,
        static_cast<uint32_t>(
            state.lab.size()
        )
    );

    if (
        ok &&
        !state.lab.empty()
    )
    {
        ok &= writeBytes(
            out,
            state.lab.data(),
            state.lab.size() * sizeof(int)
        );
    }

    // ------------------------------------------------------------------------
    // Global search state
    // ------------------------------------------------------------------------

    ok &= writeU64(
        out,
        state.usedValMask
    );

    ok &= writeU64(
        out,
        state.usedDiffMask
    );

    ok &= writeU64(
        out,
        state.searchSteps
    );

    ok &= writeI32(
        out,
        state.rootVertex
    );

    ok &= writeU64(
        out,
        state.rootInitialDomain
    );

    ok &= writeU64(
        out,
        state.rootValuesCompleted
    );

    // ------------------------------------------------------------------------
    // DFS stack
    // ------------------------------------------------------------------------

    ok &= writeU32(
        out,
        static_cast<uint32_t>(
            state.stack.size()
        )
    );

    for (const Frame& frame : state.stack)
    {
        ok &= writeI32(
            out,
            frame.v
        );

        ok &= writeU64(
            out,
            frame.domainMask
        );

        ok &= writeU64(
            out,
            frame.remainingMask
        );

        ok &= writeI32(
            out,
            frame.assignedValue
        );

        ok &= writeU64(
            out,
            frame.setDiffMask
        );
    }

    out.flush();

    if (!out)
        ok = false;

    out.close();

    if (!ok)
    {
        cerr
            << "[Checkpoint] ERROR: write failed.\n";

        remove(CHECKPOINT_TEMP);

        return false;
    }

    // ------------------------------------------------------------------------
    // Replace checkpoint only AFTER the complete temporary file exists.
    //
    // On POSIX systems rename() replaces the destination atomically.
    //
    // Therefore a crash while writing checkpoint.dat.tmp cannot corrupt the
    // previous checkpoint.dat.
    // ------------------------------------------------------------------------

    if (
        rename(
            CHECKPOINT_TEMP,
            CHECKPOINT_FILE
        ) != 0
    )
    {
        cerr
            << "[Checkpoint] ERROR: failed to replace checkpoint.\n";

        remove(CHECKPOINT_TEMP);

        return false;
    }

    int total =
        SolverState::popcount(
            state.rootInitialDomain
        );

    cout
        << "[Checkpoint] Saved: root "
        << state.rootValuesCompleted
        << "/"
        << total
        << " ("
        << fixed
        << setprecision(2)
        << state.rootProgressPercent()
        << "%)\n";

    return true;
}

// ============================================================================
// VALIDATE LOADED CHECKPOINT
// ============================================================================

static bool validateLoadedState(
    const SolverState& state
)
{
    if (state.lab.size() != V)
        return false;

    if (
        state.rootVertex < -1 ||
        state.rootVertex >= V
    )
        return false;

    if (
        state.rootInitialDomain &
        ~ALL_LABELS
    )
        return false;

    if (
        state.usedValMask &
        ~ALL_LABELS
    )
        return false;

    if (
        state.usedDiffMask &
        ~ALL_DIFFS
    )
        return false;

    // ------------------------------------------------------------------------
    // Reconstruct used label mask from lab[].
    // ------------------------------------------------------------------------

    Bitmask reconstructedValues = 0;

    for (int v = 0; v < V; ++v)
    {
        if (state.lab[v] == -1)
            continue;

        if (
            state.lab[v] < 0 ||
            state.lab[v] > m
        )
            return false;

        Bitmask bit =
            Bitmask(1) <<
            state.lab[v];

        if (reconstructedValues & bit)
            return false;

        reconstructedValues |= bit;
    }

    if (
        reconstructedValues !=
        state.usedValMask
    )
    {
        return false;
    }

    // Check graph-level consistency.
    if (
        !state.checkPartialConsistency(false)
    )
    {
        return false;
    }

    // ------------------------------------------------------------------------
    // Empty stack is valid before the first MRV decision.
    // ------------------------------------------------------------------------

    if (state.stack.empty())
    {
        if (
            state.rootVertex != -1 &&
            state.rootInitialDomain == 0
        )
        {
            return false;
        }

        return true;
    }

    // ------------------------------------------------------------------------
    // Root frame must match rootVertex.
    // ------------------------------------------------------------------------

    if (
        state.rootVertex !=
        state.stack.front().v
    )
    {
        return false;
    }

    if (state.rootInitialDomain == 0)
        return false;

    // ------------------------------------------------------------------------
    // Validate frames.
    // ------------------------------------------------------------------------

    Bitmask usedVertices = 0;

    for (size_t i = 0;
         i < state.stack.size();
         ++i)
    {
        const Frame& frame =
            state.stack[i];

        if (
            frame.v < 0 ||
            frame.v >= V
        )
        {
            return false;
        }

        Bitmask vertexBit =
            Bitmask(1) << frame.v;

        if (usedVertices & vertexBit)
            return false;

        usedVertices |= vertexBit;

        if (
            frame.domainMask &
            ~ALL_LABELS
        )
        {
            return false;
        }

        if (
            frame.remainingMask &
            ~frame.domainMask
        )
        {
            return false;
        }

        if (
            frame.setDiffMask &
            ~ALL_DIFFS
        )
        {
            return false;
        }

        if (
            frame.assignedValue != -1 &&
            (
                frame.assignedValue < 0 ||
                frame.assignedValue > m
            )
        )
        {
            return false;
        }

        if (
            state.lab[frame.v] == -1 &&
            frame.assignedValue != -1
        )
        {
            return false;
        }

        if (
            state.lab[frame.v] != -1 &&
            frame.assignedValue !=
            state.lab[frame.v]
        )
        {
            return false;
        }
    }

    return true;
}

// ============================================================================
// LOAD CHECKPOINT
// ============================================================================

static bool loadCheckpoint(
    SolverState& state
)
{
    ifstream in(
        CHECKPOINT_FILE,
        ios::binary
    );

    if (!in)
        return false;

    uint32_t magic = 0;
    uint32_t version = 0;
    uint32_t fileN = 0;
    uint32_t fileM = 0;
    uint32_t fileV = 0;

    if (
        !readU32(in, magic) ||
        !readU32(in, version) ||
        !readU32(in, fileN) ||
        !readU32(in, fileM) ||
        !readU32(in, fileV)
    )
    {
        cerr
            << "[Checkpoint] Invalid header. Starting fresh.\n";

        return false;
    }

    if (
        magic != CHECKPOINT_MAGIC ||
        version != CHECKPOINT_VERSION ||
        fileN != static_cast<uint32_t>(n) ||
        fileM != static_cast<uint32_t>(m) ||
        fileV != static_cast<uint32_t>(V)
    )
    {
        cerr
            << "[Checkpoint] Version/configuration mismatch. "
               "Starting fresh.\n";

        return false;
    }

    // ------------------------------------------------------------------------
    // Labels
    // ------------------------------------------------------------------------

    uint32_t labSize = 0;

    if (
        !readU32(in, labSize) ||
        labSize != V
    )
    {
        cerr
            << "[Checkpoint] Invalid label array size. "
               "Starting fresh.\n";

        return false;
    }

    vector<int> loadedLab(V);

    if (
        !readBytes(
            in,
            loadedLab.data(),
            loadedLab.size() * sizeof(int)
        )
    )
    {
        cerr
            << "[Checkpoint] Truncated label data. "
               "Starting fresh.\n";

        return false;
    }

    // ------------------------------------------------------------------------
    // Read into a temporary state.
    //
    // The live state is modified only after EVERYTHING validates.
    // ------------------------------------------------------------------------

    SolverState temp = state;

    temp.lab =
        move(loadedLab);

    if (
        !readU64(
            in,
            temp.usedValMask
        ) ||
        !readU64(
            in,
            temp.usedDiffMask
        ) ||
        !readU64(
            in,
            temp.searchSteps
        ) ||
        !readI32(
            in,
            temp.rootVertex
        ) ||
        !readU64(
            in,
            temp.rootInitialDomain
        ) ||
        !readU64(
            in,
            temp.rootValuesCompleted
        )
    )
    {
        cerr
            << "[Checkpoint] Truncated solver state. "
               "Starting fresh.\n";

        return false;
    }

    // ------------------------------------------------------------------------
    // DFS stack
    // ------------------------------------------------------------------------

    uint32_t stackSize = 0;

    if (
        !readU32(
            in,
            stackSize
        )
    )
    {
        cerr
            << "[Checkpoint] Missing DFS stack. "
               "Starting fresh.\n";

        return false;
    }

    if (stackSize > V)
    {
        cerr
            << "[Checkpoint] Invalid DFS stack size. "
               "Starting fresh.\n";

        return false;
    }

    temp.stack.clear();
    temp.stack.resize(stackSize);

    for (Frame& frame : temp.stack)
    {
        if (
            !readI32(
                in,
                frame.v
            ) ||
            !readU64(
                in,
                frame.domainMask
            ) ||
            !readU64(
                in,
                frame.remainingMask
            ) ||
            !readI32(
                in,
                frame.assignedValue
            ) ||
            !readU64(
                in,
                frame.setDiffMask
            )
        )
        {
            cerr
                << "[Checkpoint] Truncated DFS frame. "
                   "Starting fresh.\n";

            return false;
        }
    }

    // ------------------------------------------------------------------------
    // Validate everything before committing the state.
    // ------------------------------------------------------------------------

    if (
        !validateLoadedState(temp)
    )
    {
        cerr
            << "[Checkpoint] State validation failed. "
               "Starting fresh.\n";

        return false;
    }

    state =
        move(temp);

    return true;
}

// ============================================================================
// ITERATIVE DFS
// ============================================================================

static bool solveIterative(
    SolverState& state,
    CheckpointManager& checkpointManager
)
{
    auto lastProgressPrint =
        chrono::steady_clock::now();

    // Start the display thread
    g_displayRunning.store(true, memory_order_relaxed);
    g_displaySteps.store(0, memory_order_relaxed);
    thread displayThread(displayThreadFunc);

    while (true)
    {
        ++state.searchSteps;
        g_displaySteps.store(state.searchSteps, memory_order_relaxed);

        // --------------------------------------------------------------------
        // CHECKPOINT REQUEST
        // --------------------------------------------------------------------
        //
        // Only this thread touches SolverState.
        //
        // This makes checkpointing race-free without putting a mutex around
        // every search operation.
        // --------------------------------------------------------------------

        if (
            checkpointManager.consumeRequest()
        )
        {
            saveCheckpoint(state);
        }

        // --------------------------------------------------------------------
        // PERIODIC PROGRESS REPORT
        // --------------------------------------------------------------------

        auto now =
            chrono::steady_clock::now();

        if (
            now - lastProgressPrint >=
            chrono::seconds(30)
        )
        {
            int total =
                SolverState::popcount(
                    state.rootInitialDomain
                );

            cout
                << "\n[Progress] Root "
                << (
                    state.rootVertex >= 0
                        ? state.name[state.rootVertex]
                        : "N/A"
                )
                << ": "
                << state.rootValuesCompleted
                << "/"
                << total
                << " completed ("
                << fixed
                << setprecision(2)
                << state.rootProgressPercent()
                << "%)"
                << " | DFS depth = "
                << state.stack.size()
                << " | Nodes explored: "
                << state.searchSteps
                << "\n";

            lastProgressPrint = now;
        }

        // ====================================================================
        // NO DFS FRAME
        // ====================================================================
        //
        // Select the first/root vertex using MRV.
        // ====================================================================

        if (state.stack.empty())
        {
            if (state.complete())
            {
                g_displayRunning.store(false, memory_order_relaxed);
                if (displayThread.joinable())
                    displayThread.join();
                cerr << "\r\033[2K"; // Clear the progress line
                return true;
            }

            int bestV;
            Bitmask bestDomain;

            if (
                !state.selectMRV(
                    bestV,
                    bestDomain
                )
            )
            {
                g_displayRunning.store(false, memory_order_relaxed);
                if (displayThread.joinable())
                    displayThread.join();
                cerr << "\r\033[2K"; // Clear the progress line
                return false;
            }

            if (
                bestV == -1 ||
                bestDomain == 0
            )
            {
                g_displayRunning.store(false, memory_order_relaxed);
                if (displayThread.joinable())
                    displayThread.join();
                cerr << "\r\033[2K"; // Clear the progress line
                return false;
            }

            Frame root;

            root.v = bestV;

            root.domainMask =
                bestDomain;

            root.remainingMask =
                bestDomain;

            root.assignedValue = -1;
            root.setDiffMask = 0;

            state.stack.push_back(root);

            state.rootVertex =
                bestV;

            state.rootInitialDomain =
                bestDomain;

            state.rootValuesCompleted = 0;

            continue;
        }

        // ====================================================================
        // CURRENT FRAME
        // ====================================================================

        Frame& frame =
            state.stack.back();

        // --------------------------------------------------------------------
        // If this frame was assigned previously, its child subtree has just
        // failed. Undo the assignment before trying the next candidate.
        // --------------------------------------------------------------------

        if (
            frame.assignedValue != -1
        )
        {
            bool wasRoot =
                (
                    state.stack.size() == 1 &&
                    frame.v == state.rootVertex
                );

            state.undoFrameAssignment(frame);

            if (wasRoot)
            {
                // The entire subtree below this root candidate is exhausted.
                ++state.rootValuesCompleted;
            }
        }

        bool assigned = false;

        // ====================================================================
        // TRY REMAINING CANDIDATES
        // ====================================================================

        while (frame.remainingMask)
        {
            // Extract lowest set bit.
            int val =
                SolverState::ctz(
                    frame.remainingMask
                );

            // Remove candidate from remaining set.
            frame.remainingMask &=
                frame.remainingMask - 1ULL;

            // ---------------------------------------------------------------
            // The stored domain can be stale.
            //
            // Recheck the candidate against the CURRENT search state.
            // ---------------------------------------------------------------

            if (
                !state.isValueLegal(
                    frame.v,
                    val
                )
            )
            {
                // If this is a root candidate, it has been conclusively
                // rejected and therefore contributes to root progress.
                if (
                    state.stack.size() == 1
                )
                {
                    ++state.rootValuesCompleted;
                }

                continue;
            }

            // ---------------------------------------------------------------
            // Tentatively assign.
            // ---------------------------------------------------------------

            state.assignFrame(
                frame,
                val
            );

            // ---------------------------------------------------------------
            // Forward checking.
            // ---------------------------------------------------------------

            if (
                !state.forwardCheck(
                    frame.v
                )
            )
            {
                state.undoFrameAssignment(frame);

                if (
                    state.stack.size() == 1
                )
                {
                    ++state.rootValuesCompleted;
                }

                continue;
            }

            assigned = true;

            break;
        }

        // ====================================================================
        // SUCCESSFULLY ASSIGNED
        // ====================================================================

        if (assigned)
        {
            // All vertices assigned.
            if (state.complete())
            {
                g_displayRunning.store(false, memory_order_relaxed);
                if (displayThread.joinable())
                    displayThread.join();
                cerr << "\r\033[2K"; // Clear the progress line
                return true;
            }

            // ---------------------------------------------------------------
            // Select next vertex using MRV.
            // ---------------------------------------------------------------

            int bestV;
            Bitmask bestDomain;

            if (
                !state.selectMRV(
                    bestV,
                    bestDomain
                )
            )
            {
                // The current assignment creates an immediate contradiction.
                //
                // Keep it assigned. On the next loop iteration the current
                // frame will be undone and its next candidate tried.
                continue;
            }

            Frame child;

            child.v = bestV;

            child.domainMask =
                bestDomain;

            child.remainingMask =
                bestDomain;

            child.assignedValue = -1;
            child.setDiffMask = 0;

            state.stack.push_back(child);

            continue;
        }

        // ====================================================================
        // CURRENT FRAME EXHAUSTED
        // ====================================================================
        //
        // No remaining candidates.
        //
        // Therefore this complete subtree is impossible.
        // ====================================================================

        bool wasRoot =
            (state.stack.size() == 1);

        state.popExhaustedFrame();

        if (wasRoot)
        {
            // Every root candidate has been exhausted.
            g_displayRunning.store(false, memory_order_relaxed);
            if (displayThread.joinable())
                displayThread.join();
            cerr << "\r\033[2K"; // Clear the progress line
            return false;
        }
    }
}

// ============================================================================
// PRINT SOLUTION
// ============================================================================

static void printSolution(
    const SolverState& state
)
{
    cout
        << "\n[SOLUTION FOUND] "
           "(independently verified)\n\n";

    for (int v = 0; v < V; ++v)
    {
        cout
            << "  "
            << setw(4)
            << left
            << state.name[v]
            << " = "
            << state.lab[v]
            << '\n';
    }
}

// ============================================================================
// MAIN
// ============================================================================

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cout
        << "======================================================================\n"
        << " Graceful Labeling Solver - Crown Graph P(5)\n"
        << " Bitmask domains + MRV + forward checking + symmetry breaking\n"
        << " Iterative DFS + resumable 30-minute checkpointing\n"
        << "======================================================================\n\n";

    // ------------------------------------------------------------------------
    // Construct immutable graph data.
    // ------------------------------------------------------------------------

    SolverState state;

    state.buildGraph();
    state.initNames();
    state.initOrderMasks();

    // ------------------------------------------------------------------------
    // Try to resume.
    // ------------------------------------------------------------------------

    bool resumed =
        loadCheckpoint(state);

    if (!resumed)
    {
        state.initializeFresh();

        cout
            << "[Startup] No valid checkpoint found. "
               "Starting a fresh search.\n";
    }
    else
    {
        cout
            << "[Startup] Valid checkpoint found. "
               "Resuming previous search.\n";
    }

    // ------------------------------------------------------------------------
    // Basic information.
    // ------------------------------------------------------------------------

    cout
        << "n = "
        << n
        << ", vertices = "
        << V
        << ", edges = "
        << m
        << ", labels = [0,"
        << m
        << "]\n";

    cout
        << "Fixed labels: a = 0, b5 = "
        << m
        << '\n';

    cout
        << "Symmetry: b1 < b2 < ... < b4\n\n";

    // ------------------------------------------------------------------------
    // Verify state before searching.
    // ------------------------------------------------------------------------

    cout
        << "Checking partial state consistency...\n";

    if (
        !state.checkPartialConsistency(true)
    )
    {
        cerr
            << "[ERROR] Initial/checkpoint state is inconsistent.\n";

        return EXIT_FAILURE;
    }

    cout
        << "State is consistent.\n\n";

    // ------------------------------------------------------------------------
    // Start checkpoint timer.
    // ------------------------------------------------------------------------

    CheckpointManager checkpointManager;

    checkpointManager.start();

    // ------------------------------------------------------------------------
    // Search.
    // ------------------------------------------------------------------------

    auto t0 =
        chrono::steady_clock::now();

    bool found =
        solveIterative(
            state,
            checkpointManager
        );

    auto t1 =
        chrono::steady_clock::now();

    checkpointManager.stop();

    double seconds =
        chrono::duration<double>(
            t1 - t0
        ).count();

    // ------------------------------------------------------------------------
    // Independent verification.
    // ------------------------------------------------------------------------

    if (
        found &&
        !state.verifySolution()
    )
    {
        cerr
            << "[INTERNAL ERROR] Search reported a solution, "
               "but independent verification failed.\n";

        found = false;
    }

    // ------------------------------------------------------------------------
    // Final result.
    // ------------------------------------------------------------------------

    if (found)
    {
        printSolution(state);

        // Search is definitively complete.
        remove(CHECKPOINT_FILE);
        remove(CHECKPOINT_TEMP);
    }
    else
    {
        cout
            << "\n[SEARCH EXHAUSTED]\n"
            << "No graceful labeling exists under the current\n"
            << "fixed anchors and symmetry-breaking convention.\n";

        // There is nothing left to resume.
        remove(CHECKPOINT_FILE);
        remove(CHECKPOINT_TEMP);
    }

    // ------------------------------------------------------------------------
    // Summary.
    // ------------------------------------------------------------------------

    int rootTotal =
        SolverState::popcount(
            state.rootInitialDomain
        );

    cout
        << "\n"
        << "======================================================================\n"
        << "Search summary\n"
        << "======================================================================\n";

    cout
        << "Root vertex: "
        << (
            state.rootVertex >= 0
                ? state.name[state.rootVertex]
                : "N/A"
        )
        << '\n';

    cout
        << "Root candidates completed: "
        << state.rootValuesCompleted
        << "/"
        << rootTotal
        << '\n';

    cout
        << "Root progress: "
        << fixed
        << setprecision(2)
        << state.rootProgressPercent()
        << "%\n";

    // Retained only as a diagnostic statistic.
    cout
        << "Total nodes explored: "
        << state.searchSteps
        << '\n';

    cout
        << "Elapsed time: "
        << fixed
        << setprecision(3)
        << seconds
        << " s ("
        << fixed
        << setprecision(2)
        << (seconds / 60.0)
        << " minutes)\n";

    return EXIT_SUCCESS;
}