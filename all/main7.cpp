#include <algorithm>
#include <array>
#include <atomic>
// #include <bit>
#include<bits/stdc++.h>
#include <chrono>
#include <condition_variable>
#include <csignal>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <mutex>
#include <string>
#include <thread>
#include <utility>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

// ============================================================================
// Graceful Labeling Solver for the Crown Graph P(7)
//
// Graph:
//
//   a -- b_i -- c_j -- d,   i != j
//
// Vertices:
//
//   0       = a
//   1..7    = b_1..b_7
//   8..14   = c_1..c_7
//   15      = d
//
// Number of edges:
//
//   m = n^2 + n = 56
//
// Therefore:
//
//   labels       = 0..56
//   differences  = 1..56
//
// Fixed by graph symmetry + label complementation:
//
//   a  = 0
//   b7 = 56
//
// Symmetry breaking:
//
//   b1 < b2 < ... < b6
//
// The checkpoint format is explicitly encoded as little-endian fixed-width
// integers, so it is independent of sizeof(int), native integer layout, and
// host endianness.
//
// NOTE ON SCOPE (n and multithreading):
// n, m, and V remain compile-time constants. Making n a runtime parameter
// would require re-deriving LABEL_COUNT/Bitmask width at runtime (the
// current design relies on a single uint64_t bitmask, which is only valid
// for n <= 7 per the static_assert below); that is a materially different
// data-structure design, not a local fix, so it has intentionally been left
// alone here rather than half-generalized.
//
// Likewise, the DFS itself remains single-threaded. Parallelizing it safely
// (e.g. splitting the root's candidate values across worker threads) would
// require redesigning the checkpoint format to represent multiple
// concurrent DFS stacks and would meaningfully increase the risk surface of
// the one thing this file is most careful about: never persisting or
// resuming from an inconsistent state. That tradeoff was not taken here.
// ============================================================================

static constexpr int n = 7;
static constexpr int m = n * n + n;       // 56
static constexpr int V = 2 * n + 2;       // 16
static constexpr int LABEL_COUNT = m + 1; // 57

using Bitmask = uint64_t;

static_assert(LABEL_COUNT <= 64,
              "The uint64_t bitmask optimization requires at most 64 labels.");

// Bits 0..56 are valid.
static constexpr Bitmask ALL_LABELS =
    (Bitmask(1) << LABEL_COUNT) - 1ULL;

// Difference 0 is never legal. Valid difference bits are 1..56.
static constexpr Bitmask ALL_DIFFS = ALL_LABELS & ~Bitmask(1);

// ============================================================================
// CHECKPOINT CONSTANTS
// ============================================================================

static constexpr uint32_t CHECKPOINT_MAGIC = 0x4E435348U;
static constexpr uint32_t CHECKPOINT_VERSION = 4U;

static constexpr const char* CHECKPOINT_FILE = "checkpoint.dat";
static constexpr const char* CHECKPOINT_TEMP = "checkpoint.dat.tmp";

static constexpr auto CHECKPOINT_PERIOD = chrono::minutes(30);
static constexpr auto PROGRESS_PERIOD = chrono::seconds(30);
static constexpr int CHECKPOINT_SAVE_MAX_ATTEMPTS = 3;
static constexpr auto CHECKPOINT_SAVE_RETRY_DELAY = chrono::seconds(2);

// ============================================================================
// GRACEFUL SHUTDOWN (SIGINT / SIGTERM)
// ============================================================================
//
// The signal handler only sets an atomic flag. All actual work (saving a
// checkpoint, printing, exiting) happens on the DFS thread at a safe point,
// exactly like the timer-driven checkpoint request below.
// ============================================================================

static std::atomic<bool> g_shutdownRequested{false};

static void handleShutdownSignal(int /*signum*/)
{
    g_shutdownRequested.store(true, std::memory_order_relaxed);
}

// ============================================================================
// SEARCH RESULT
// ============================================================================

enum class SearchResult
{
    Found,
    Exhausted,
    Interrupted,
    CheckpointFailure
};

// ============================================================================
// DFS FRAME
// ============================================================================

struct Frame
{
    int32_t v = -1;

    // Exact domain calculated when this frame was created.
    Bitmask domainMask = 0;

    // Candidates in domainMask that have not yet been attempted.
    Bitmask remainingMask = 0;

    // Currently assigned value for this frame.
    // -1 means this frame currently has no active assignment.
    int32_t assignedValue = -1;

    // Differences introduced when assignedValue was assigned.
    Bitmask setDiffMask = 0;
};

// ============================================================================
// SOLVER STATE
// ============================================================================

struct SolverState
{
    vector<vector<int>> adj;
    vector<string> name;
    vector<int> lab;
    vector<Frame> stack;

    // Bit k == 1 means label k is already used.
    Bitmask usedValMask = 0;

    // Bit d == 1 means difference d is already used.
    // This includes the fixed edge a-b7, whose difference is 56.
    Bitmask usedDiffMask = 0;

    // Actual number of committed assignments explored during DFS.
    uint64_t nodesExplored = 0;

    // Root-level progress information.
    int rootVertex = -1;
    Bitmask rootInitialDomain = 0;
    uint64_t rootValuesCompleted = 0;

    // Precomputed ordering masks.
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

                const int c = n + j;
                adj[i].push_back(c);
                adj[c].push_back(i);
            }
        }

        // c_j -- d
        for (int j = 1; j <= n; ++j)
        {
            const int c = n + j;
            const int d = 2 * n + 1;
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
            const Bitmask lower =
                (x == 0) ? 0ULL : ((Bitmask(1) << x) - 1ULL);

            const Bitmask through =
                (Bitmask(1) << (x + 1)) - 1ULL;

            const Bitmask upper = ALL_LABELS & ~through;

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

        nodesExplored = 0;

        rootVertex = -1;
        rootInitialDomain = 0;
        rootValuesCompleted = 0;

        // Fixed anchors.
        lab[0] = 0;
        lab[7] = m;

        usedValMask =
            (Bitmask(1) << 0) |
            (Bitmask(1) << m);

        // Fixed edge a-b7 has difference |0-56| = 56.
        usedDiffMask = Bitmask(1) << m;
    }

    // ========================================================================
    // PORTABLE BIT OPERATIONS
    // ========================================================================
    // std::countr_zero / std::popcount (C++20, <bit>) are part of the
    // standard library rather than a compiler-specific extension, so they
    // are portable across conforming C++20 toolchains while still compiling
    // down to a single hardware instruction (TZCNT/POPCNT or equivalent)
    // wherever the target supports it. This replaces the previous hand
    // rolled O(bits) loops, which were the hottest code in the program
    // (called from isValueLegal/computeDomain on every candidate label of
    // every DFS node).
    // ========================================================================

    static int ctz(Bitmask x)
    {
        // Callers must provide a non-zero mask.
        return std::countr_zero(x);
    }

    static int popcount(Bitmask x)
    {
        return std::popcount(x);
    }

    // ========================================================================
    // SYMMETRY GROUP
    // ========================================================================

    static bool inOrderGroup(int v)
    {
        // b1..b6
        return v >= 1 && v <= n - 1;
    }

    // ========================================================================
    // ORDERING BOUNDS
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

    bool isValueLegal(
        int v,
        int val
    ) const
    {
        if (val < 0 || val > m)
            return false;

        // Label must be unused.
        const Bitmask valueBit = Bitmask(1) << val;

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
        Bitmask localDiffMask = 0;

        for (int w : adj[v])
        {
            if (lab[w] == -1)
                continue;

            const int d = abs(val - lab[w]);

            if (d < 1 || d > m)
                return false;

            const Bitmask diffBit = Bitmask(1) << d;

            if (usedDiffMask & diffBit)
                return false;

            if (localDiffMask & diffBit)
                return false;

            localDiffMask |= diffBit;
        }

        return true;
    }

    // ========================================================================
    // COMPUTE DOMAIN
    // ========================================================================

    Bitmask computeDomain(
        int v,
        bool stopAtFirst = false
    ) const
    {
        if (lab[v] != -1)
            return 0;

        Bitmask candidates =
            ALL_LABELS & ~usedValMask;

        // Apply b-order restrictions.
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

        while (candidates)
        {
            const int val = ctz(candidates);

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

            const int d = abs(val - lab[w]);
            diffs |= Bitmask(1) << d;
        }

        return diffs;
    }

    // ========================================================================
    // MRV VARIABLE SELECTION + FULL GLOBAL FORWARD CHECK
    // ========================================================================
    // This single pass does two jobs at once, and does them for every
    // unassigned vertex, not just graph-neighbors of the last assignment:
    //
    //   1. Forward checking: if ANY unassigned vertex has an empty domain
    //      under the current global usedValMask/usedDiffMask/order bounds,
    //      the current partial assignment is dead and this returns false
    //      immediately.
    //   2. MRV selection: among all unassigned vertices with a non-empty
    //      domain, pick the one with the smallest domain (ties broken by
    //      higher degree) as the next branching variable.
    //
    // A difference introduced by an assignment can invalidate a candidate
    // for ANY other unassigned vertex that shares that difference against
    // some other already-assigned vertex -- not just vertices adjacent to
    // the one that was just assigned. Restricting the check to "affected"
    // neighbors (as a narrower forward-check used to) is therefore
    // incomplete pruning: it doesn't produce wrong answers (isValueLegal is
    // still checked against the live global masks before every real
    // assignment), but it lets dead branches survive several levels deeper
    // than necessary. Checking every unassigned vertex here is both
    // strictly stronger pruning and removes the previous duplicated work
    // where a narrow forward-check and a separate full MRV scan each
    // recomputed overlapping domains after every assignment.
    // ========================================================================

    bool selectMRVWithFullCheck(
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

            const Bitmask domain = computeDomain(v);
            const int size = popcount(domain);

            if (size == 0)
            {
                bestV = v;
                bestDomain = 0;
                return false;
            }

            const int degree =
                static_cast<int>(adj[v].size());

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
        const Bitmask diffMask =
            differencesForAssignment(
                frame.v,
                val
            );

        lab[frame.v] = val;

        usedValMask |=
            Bitmask(1) << val;

        usedDiffMask |=
            diffMask;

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

        const int val = frame.assignedValue;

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
        const int total =
            popcount(rootInitialDomain);

        if (total <= 0)
            return 0.0;

        const double progress =
            100.0 *
            static_cast<double>(
                rootValuesCompleted
            ) /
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
        // Basic shape.
        // --------------------------------------------------------------------

        if (lab.size() != V)
            return false;

        // --------------------------------------------------------------------
        // Fixed anchors.
        // --------------------------------------------------------------------

        if (lab[0] != 0 || lab[7] != m)
        {
            if (verbose)
            {
                cerr
                    << "  ! fixed anchors must satisfy a=0 and b7="
                    << m
                    << '\n';
            }

            return false;
        }

        // --------------------------------------------------------------------
        // Vertex labels.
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

            const Bitmask bit =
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
        // Assigned edge differences.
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
                {
                    continue;
                }

                const int d =
                    abs(
                        lab[u] -
                        lab[w]
                    );

                if (
                    d < 1 ||
                    d > m
                )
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

                const Bitmask bit =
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

        // The global used-difference mask must exactly match the assigned edges.
        if (diffMask != usedDiffMask)
        {
            if (verbose)
            {
                cerr
                    << "  ! usedDiffMask does not match the assigned edge "
                       "differences\n";
            }

            return false;
        }

        // The global used-label mask must exactly match lab[].
        if (valueMask != usedValMask)
        {
            if (verbose)
            {
                cerr
                    << "  ! usedValMask does not match lab[]\n";
            }

            return false;
        }

        // --------------------------------------------------------------------
        // Symmetry-breaking ordering.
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
                        << "  ! b1 < b2 < ... < b6 violated at b"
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
            const Bitmask bit =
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

                const int d =
                    abs(
                        lab[u] -
                        lab[w]
                    );

                if (
                    d < 1 ||
                    d > m
                )
                {
                    return false;
                }

                const Bitmask bit =
                    Bitmask(1) << d;

                if (diffMask & bit)
                    return false;

                diffMask |= bit;
            }
        }

        // P(7) has exactly 56 edges and therefore must realize every
        // difference 1..56 exactly once.
        if (edgeCount != m)
            return false;

        if (valueMask != ALL_LABELS)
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
// PORTABLE CHECKPOINT IO
// ============================================================================
//
// Values are explicitly stored as little-endian fixed-width quantities.
//
// Signed values in this application are restricted to -1 or non-negative
// int32 values, so 0xFFFFFFFF is used as the portable -1 sentinel.
// ============================================================================

static bool writeU32LE(
    ofstream& out,
    uint32_t x
)
{
    const unsigned char bytes[4] =
    {
        static_cast<unsigned char>(
            x & 0xFFU
        ),

        static_cast<unsigned char>(
            (x >> 8) & 0xFFU
        ),

        static_cast<unsigned char>(
            (x >> 16) & 0xFFU
        ),

        static_cast<unsigned char>(
            (x >> 24) & 0xFFU
        )
    };

    out.write(
        reinterpret_cast<
            const char*
        >(bytes),
        4
    );

    return static_cast<bool>(out);
}

static bool readU32LE(
    ifstream& in,
    uint32_t& x
)
{
    unsigned char bytes[4];

    in.read(
        reinterpret_cast<
            char*
        >(bytes),
        4
    );

    if (!in)
        return false;

    x =
        static_cast<uint32_t>(bytes[0]) |
        (static_cast<uint32_t>(bytes[1]) << 8) |
        (static_cast<uint32_t>(bytes[2]) << 16) |
        (static_cast<uint32_t>(bytes[3]) << 24);

    return true;
}

static bool writeI32LE(
    ofstream& out,
    int32_t x
)
{
    const uint32_t encoded =
        (x == -1)
            ? 0xFFFFFFFFU
            : static_cast<uint32_t>(x);

    return writeU32LE(
        out,
        encoded
    );
}

static bool readI32LE(
    ifstream& in,
    int32_t& x
)
{
    uint32_t encoded = 0;

    if (!readU32LE(in, encoded))
        return false;

    if (encoded == 0xFFFFFFFFU)
    {
        x = -1;
        return true;
    }

    if (
        encoded >
        static_cast<
            uint32_t
        >(
            numeric_limits<
                int32_t
            >::max()
        )
    )
    {
        return false;
    }

    x =
        static_cast<
            int32_t
        >(encoded);

    return true;
}

static bool writeU64LE(
    ofstream& out,
    uint64_t x
)
{
    const unsigned char bytes[8] =
    {
        static_cast<unsigned char>(
            x & 0xFFULL
        ),

        static_cast<unsigned char>(
            (x >> 8) & 0xFFULL
        ),

        static_cast<unsigned char>(
            (x >> 16) & 0xFFULL
        ),

        static_cast<unsigned char>(
            (x >> 24) & 0xFFULL
        ),

        static_cast<unsigned char>(
            (x >> 32) & 0xFFULL
        ),

        static_cast<unsigned char>(
            (x >> 40) & 0xFFULL
        ),

        static_cast<unsigned char>(
            (x >> 48) & 0xFFULL
        ),

        static_cast<unsigned char>(
            (x >> 56) & 0xFFULL
        )
    };

    out.write(
        reinterpret_cast<
            const char*
        >(bytes),
        8
    );

    return static_cast<bool>(out);
}

static bool readU64LE(
    ifstream& in,
    uint64_t& x
)
{
    unsigned char bytes[8];

    in.read(
        reinterpret_cast<
            char*
        >(bytes),
        8
    );

    if (!in)
        return false;

    x =
        static_cast<uint64_t>(bytes[0]) |
        (static_cast<uint64_t>(bytes[1]) << 8) |
        (static_cast<uint64_t>(bytes[2]) << 16) |
        (static_cast<uint64_t>(bytes[3]) << 24) |
        (static_cast<uint64_t>(bytes[4]) << 32) |
        (static_cast<uint64_t>(bytes[5]) << 40) |
        (static_cast<uint64_t>(bytes[6]) << 48) |
        (static_cast<uint64_t>(bytes[7]) << 56);

    return true;
}

// ============================================================================
// CHECKPOINT FILE REPLACEMENT
// ============================================================================

static bool replaceCheckpointFile(
    const char* tempPath,
    const char* finalPath
)
{
#ifdef _WIN32

    return
        MoveFileExA(
            tempPath,
            finalPath,
            MOVEFILE_REPLACE_EXISTING |
            MOVEFILE_WRITE_THROUGH
        ) != 0;

#else

    // Both files are in the same directory, so POSIX rename provides
    // atomic replacement of the destination.
    return
        std::rename(
            tempPath,
            finalPath
        ) == 0;

#endif
}

// ============================================================================
// CHECKPOINT VALIDATION
// ============================================================================

static bool validateLoadedState(
    const SolverState& state
)
{
    if (state.lab.size() != V)
        return false;

    if (
        state.stack.size() >
        static_cast<size_t>(V)
    )
    {
        return false;
    }

    if (
        state.rootVertex < -1 ||
        state.rootVertex >= V
    )
    {
        return false;
    }

    if (
        state.rootInitialDomain &
        ~ALL_LABELS
    )
    {
        return false;
    }

    if (
        state.usedValMask &
        ~ALL_LABELS
    )
    {
        return false;
    }

    if (
        state.usedDiffMask &
        ~ALL_DIFFS
    )
    {
        return false;
    }

    // Fixed anchors are part of the problem definition.
    if (
        state.lab[0] != 0 ||
        state.lab[7] != m
    )
    {
        return false;
    }

    // The exact masks implied by lab[] must already be correct.
    if (
        !state.checkPartialConsistency(false)
    )
    {
        return false;
    }

    // Reconstruct the initial root choice from a fresh initial state.
    // This verifies rootVertex/rootInitialDomain exactly.
    SolverState fresh = state;

    fresh.initializeFresh();

    int expectedRoot = -1;
    Bitmask expectedRootDomain = 0;

    if (
        !fresh.selectMRVWithFullCheck(
            expectedRoot,
            expectedRootDomain
        )
    )
    {
        return false;
    }

    // Empty stack means the checkpoint is immediately before
    // the first MRV decision.
    if (state.stack.empty())
    {
        if (
            state.rootVertex != -1 ||
            state.rootInitialDomain != 0 ||
            state.rootValuesCompleted != 0
        )
        {
            return false;
        }

        for (int v = 0; v < V; ++v)
        {
            if (
                v != 0 &&
                v != 7 &&
                state.lab[v] != -1
            )
            {
                return false;
            }
        }

        return
            state.usedValMask ==
                fresh.usedValMask &&
            state.usedDiffMask ==
                fresh.usedDiffMask;
    }

    if (
        state.rootVertex !=
        state.stack.front().v
    )
    {
        return false;
    }

    if (
        state.rootVertex != expectedRoot ||
        state.rootInitialDomain != expectedRootDomain
    )
    {
        return false;
    }

    if (
        state.rootValuesCompleted >
        static_cast<uint64_t>(
            SolverState::popcount(
                state.rootInitialDomain
            )
        )
    )
    {
        return false;
    }

    // ------------------------------------------------------------------------
    // Reconstruct the exact DFS prefix represented by the stack.
    // ------------------------------------------------------------------------

    SolverState reconstructed = fresh;

    reconstructed.stack.clear();
    reconstructed.rootVertex =
        state.rootVertex;

    reconstructed.rootInitialDomain =
        state.rootInitialDomain;

    reconstructed.rootValuesCompleted =
        state.rootValuesCompleted;

    reconstructed.nodesExplored =
        state.nodesExplored;

    for (
        size_t i = 0;
        i < state.stack.size();
        ++i
    )
    {
        const Frame& stored =
            state.stack[i];

        if (
            stored.v < 0 ||
            stored.v >= V
        )
        {
            return false;
        }

        if (
            reconstructed.lab[
                stored.v
            ] != -1
        )
        {
            return false;
        }

        // This is exactly the domain that existed when this frame
        // was originally created.
        const Bitmask expectedDomain =
            reconstructed.computeDomain(
                stored.v
            );

        if (
            stored.domainMask !=
            expectedDomain
        )
        {
            return false;
        }

        if (
            stored.remainingMask &
            ~stored.domainMask
        )
        {
            return false;
        }

        // An unassigned frame can only be the top frame.
        if (
            stored.assignedValue == -1
        )
        {
            if (
                i + 1 !=
                state.stack.size()
            )
            {
                return false;
            }

            if (stored.setDiffMask != 0)
                return false;

            // A live top frame must still have a candidate available.
            if (stored.remainingMask == 0)
                return false;

            reconstructed.stack.push_back(
                stored
            );

            continue;
        }

        if (
            stored.assignedValue < 0 ||
            stored.assignedValue > m
        )
        {
            return false;
        }

        const Bitmask assignedBit =
            Bitmask(1) <<
            stored.assignedValue;

        // The assigned value was removed from remainingMask before assignment.
        if (
            stored.remainingMask &
            assignedBit
        )
        {
            return false;
        }

        if (
            !(stored.domainMask &
              assignedBit)
        )
        {
            return false;
        }

        // Validate the assignment against exactly the state that existed
        // when this frame made its decision.
        if (
            !reconstructed.isValueLegal(
                stored.v,
                stored.assignedValue
            )
        )
        {
            return false;
        }

        Frame copy = stored;

        reconstructed.stack.push_back(
            copy
        );

        reconstructed.assignFrame(
            reconstructed.stack.back(),
            stored.assignedValue
        );

        if (
            reconstructed.stack.back().setDiffMask !=
            stored.setDiffMask
        )
        {
            return false;
        }
    }

    if (
        reconstructed.lab !=
        state.lab
    )
    {
        return false;
    }

    if (
        reconstructed.usedValMask !=
        state.usedValMask
    )
    {
        return false;
    }

    if (
        reconstructed.usedDiffMask !=
        state.usedDiffMask
    )
    {
        return false;
    }

    return true;
}

// ============================================================================
// SAVE CHECKPOINT
// ============================================================================

static bool saveCheckpoint(
    const SolverState& state,
    const char* finalPath = CHECKPOINT_FILE,
    const char* tempPath = CHECKPOINT_TEMP
)
{
    // Never write an internally inconsistent state.
    if (
        !state.checkPartialConsistency(false)
    )
    {
        cerr
            << "[Checkpoint] ERROR: refusing to save "
               "an inconsistent state.\n";

        return false;
    }

    ofstream out(
        tempPath,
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

    ok =
        ok &&
        writeU32LE(
            out,
            CHECKPOINT_MAGIC
        );

    ok =
        ok &&
        writeU32LE(
            out,
            CHECKPOINT_VERSION
        );

    ok =
        ok &&
        writeU32LE(
            out,
            static_cast<uint32_t>(n)
        );

    ok =
        ok &&
        writeU32LE(
            out,
            static_cast<uint32_t>(m)
        );

    ok =
        ok &&
        writeU32LE(
            out,
            static_cast<uint32_t>(V)
        );

    // ------------------------------------------------------------------------
    // Labels
    // ------------------------------------------------------------------------
    // Explicit int32 encoding instead of raw vector<int> bytes.
    // ------------------------------------------------------------------------

    ok =
        ok &&
        writeU32LE(
            out,
            static_cast<uint32_t>(
                state.lab.size()
            )
        );

    for (int label : state.lab)
    {
        if (
            label < -1 ||
            label > m
        )
        {
            ok = false;
            break;
        }

        ok =
            ok &&
            writeI32LE(
                out,
                static_cast<int32_t>(label)
            );
    }

    // ------------------------------------------------------------------------
    // Global state
    // ------------------------------------------------------------------------

    ok =
        ok &&
        writeU64LE(
            out,
            state.usedValMask
        );

    ok =
        ok &&
        writeU64LE(
            out,
            state.usedDiffMask
        );

    ok =
        ok &&
        writeU64LE(
            out,
            state.nodesExplored
        );

    ok =
        ok &&
        writeI32LE(
            out,
            static_cast<int32_t>(
                state.rootVertex
            )
        );

    ok =
        ok &&
        writeU64LE(
            out,
            state.rootInitialDomain
        );

    ok =
        ok &&
        writeU64LE(
            out,
            state.rootValuesCompleted
        );

    // ------------------------------------------------------------------------
    // DFS stack
    // ------------------------------------------------------------------------

    if (
        state.stack.size() >
        static_cast<size_t>(
            numeric_limits<uint32_t>::max()
        )
    )
    {
        ok = false;
    }
    else
    {
        ok =
            ok &&
            writeU32LE(
                out,
                static_cast<uint32_t>(
                    state.stack.size()
                )
            );
    }

    for (
        const Frame& frame :
        state.stack
    )
    {
        ok =
            ok &&
            writeI32LE(
                out,
                frame.v
            );

        ok =
            ok &&
            writeU64LE(
                out,
                frame.domainMask
            );

        ok =
            ok &&
            writeU64LE(
                out,
                frame.remainingMask
            );

        ok =
            ok &&
            writeI32LE(
                out,
                frame.assignedValue
            );

        ok =
            ok &&
            writeU64LE(
                out,
                frame.setDiffMask
            );
    }

    // ------------------------------------------------------------------------
    // Flush + close validation
    // ------------------------------------------------------------------------

    out.flush();

    if (!out)
        ok = false;

    out.close();

    if (out.fail())
        ok = false;

    if (!ok)
    {
        cerr
            << "[Checkpoint] ERROR: write/flush/close failed.\n";

        std::remove(
            tempPath
        );

        return false;
    }

    // ------------------------------------------------------------------------
    // Atomic replacement
    // ------------------------------------------------------------------------

    if (
        !replaceCheckpointFile(tempPath, finalPath)
    )
    {
        cerr
            << "[Checkpoint] ERROR: failed to atomically "
               "replace checkpoint.\n";

        std::remove(
            tempPath
        );

        return false;
    }

    const int total =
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
// SAVE CHECKPOINT WITH RETRY
// ============================================================================
// A single transient failure (disk momentarily full, a brief permission or
// antivirus lock, etc.) should not necessarily be fatal for a search that
// may run for hours. This retries a bounded number of times with a short
// delay before giving up; only a persistent failure aborts the search, and
// only because continuing without any valid resume point would risk losing
// the entire run.
// ============================================================================

static bool saveCheckpointWithRetry(
    const SolverState& state,
    const char* finalPath = CHECKPOINT_FILE,
    const char* tempPath = CHECKPOINT_TEMP,
    int maxAttempts = CHECKPOINT_SAVE_MAX_ATTEMPTS
)
{
    for (int attempt = 1; attempt <= maxAttempts; ++attempt)
    {
        if (saveCheckpoint(state, finalPath, tempPath))
            return true;

        cerr
            << "[Checkpoint] Save attempt "
            << attempt
            << "/"
            << maxAttempts
            << " failed.\n";

        if (attempt < maxAttempts)
        {
            std::this_thread::sleep_for(
                CHECKPOINT_SAVE_RETRY_DELAY
            );
        }
    }

    return false;
}

// ============================================================================
// LOAD CHECKPOINT
// ============================================================================

static bool loadCheckpoint(
    SolverState& state,
    const char* finalPath = CHECKPOINT_FILE
)
{
    ifstream in(
        finalPath,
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
        !readU32LE(
            in,
            magic
        ) ||
        !readU32LE(
            in,
            version
        ) ||
        !readU32LE(
            in,
            fileN
        ) ||
        !readU32LE(
            in,
            fileM
        ) ||
        !readU32LE(
            in,
            fileV
        )
    )
    {
        cerr
            << "[Checkpoint] Invalid header. "
               "Starting fresh.\n";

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
        !readU32LE(
            in,
            labSize
        ) ||
        labSize != static_cast<uint32_t>(V)
    )
    {
        cerr
            << "[Checkpoint] Invalid label array size. "
               "Starting fresh.\n";

        return false;
    }

    vector<int> loadedLab(
        V,
        -1
    );

    for (int& label : loadedLab)
    {
        int32_t encoded = -1;

        if (
            !readI32LE(
                in,
                encoded
            )
        )
        {
            cerr
                << "[Checkpoint] Truncated label data. "
                   "Starting fresh.\n";

            return false;
        }

        if (
            encoded < -1 ||
            encoded > m
        )
        {
            cerr
                << "[Checkpoint] Invalid label value. "
                   "Starting fresh.\n";

            return false;
        }

        label =
            static_cast<int>(
                encoded
            );
    }

    // ------------------------------------------------------------------------
    // Read into a temporary state.
    // ------------------------------------------------------------------------

    SolverState temp = state;

    temp.lab =
        move(loadedLab);

    if (
        !readU64LE(
            in,
            temp.usedValMask
        ) ||
        !readU64LE(
            in,
            temp.usedDiffMask
        ) ||
        !readU64LE(
            in,
            temp.nodesExplored
        )
    )
    {
        cerr
            << "[Checkpoint] Truncated solver state. "
               "Starting fresh.\n";

        return false;
    }

    int32_t rootVertex = -1;

    if (
        !readI32LE(
            in,
            rootVertex
        ) ||
        !readU64LE(
            in,
            temp.rootInitialDomain
        ) ||
        !readU64LE(
            in,
            temp.rootValuesCompleted
        )
    )
    {
        cerr
            << "[Checkpoint] Truncated root state. "
               "Starting fresh.\n";

        return false;
    }

    temp.rootVertex =
        static_cast<int>(
            rootVertex
        );

    // ------------------------------------------------------------------------
    // DFS stack
    // ------------------------------------------------------------------------

    uint32_t stackSize = 0;

    if (
        !readU32LE(
            in,
            stackSize
        ) ||
        stackSize >
            static_cast<uint32_t>(V)
    )
    {
        cerr
            << "[Checkpoint] Invalid DFS stack size. "
               "Starting fresh.\n";

        return false;
    }

    temp.stack.clear();
    temp.stack.resize(
        stackSize
    );

    for (
        Frame& frame :
        temp.stack
    )
    {
        int32_t v = -1;
        int32_t assignedValue = -1;

        if (
            !readI32LE(
                in,
                v
            ) ||
            !readU64LE(
                in,
                frame.domainMask
            ) ||
            !readU64LE(
                in,
                frame.remainingMask
            ) ||
            !readI32LE(
                in,
                assignedValue
            ) ||
            !readU64LE(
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

        frame.v = v;
        frame.assignedValue = assignedValue;
    }

    // Reject unexpected trailing bytes.
    char extra = 0;

    if (
        in.read(
            &extra,
            1
        )
    )
    {
        cerr
            << "[Checkpoint] Unexpected trailing data. "
               "Starting fresh.\n";

        return false;
    }

    // ------------------------------------------------------------------------
    // Validate everything before committing.
    // ------------------------------------------------------------------------

    if (
        !validateLoadedState(
            temp
        )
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
// SELF-TEST: CHECKPOINT SAVE/LOAD ROUND TRIP
// ============================================================================
// The checkpoint format is the most intricate and highest-risk part of this
// file (manual little-endian encoding, a -1 sentinel, full DFS-stack
// reconstruction). This exercises save -> load -> compare against a small
// synthetic partial state, using dedicated file names so it never touches a
// real in-progress checkpoint. It runs once at startup before any real
// checkpoint is loaded or written.
// ============================================================================

static bool selfTestCheckpointRoundTrip()
{
    static constexpr const char* TEST_FILE = "checkpoint_selftest.dat";
    static constexpr const char* TEST_TEMP = "checkpoint_selftest.dat.tmp";

    SolverState original;
    original.buildGraph();
    original.initNames();
    original.initOrderMasks();
    original.initializeFresh();

    int bestV = -1;
    Bitmask bestDomain = 0;

    if (
        !original.selectMRVWithFullCheck(bestV, bestDomain) ||
        bestV == -1
    )
    {
        cerr << "[SelfTest] Could not select a root vertex.\n";
        return false;
    }

    Frame root;
    root.v = bestV;
    root.domainMask = bestDomain;
    root.remainingMask = bestDomain;
    root.assignedValue = -1;
    root.setDiffMask = 0;

    original.stack.push_back(root);
    original.rootVertex = bestV;
    original.rootInitialDomain = bestDomain;
    original.rootValuesCompleted = 0;

    // Exercise the "assigned frame" serialization path too, not just an
    // empty/unassigned top frame.
    Frame& top = original.stack.back();
    const int val = SolverState::ctz(top.remainingMask);
    top.remainingMask &= top.remainingMask - 1ULL;
    original.assignFrame(top, val);
    ++original.nodesExplored;

    const bool saved =
        saveCheckpoint(original, TEST_FILE, TEST_TEMP);

    if (!saved)
    {
        cerr << "[SelfTest] Round-trip save failed.\n";
        std::remove(TEST_FILE);
        std::remove(TEST_TEMP);
        return false;
    }

    SolverState loaded;
    loaded.buildGraph();
    loaded.initNames();
    loaded.initOrderMasks();

    const bool loadedOk =
        loadCheckpoint(loaded, TEST_FILE);

    std::remove(TEST_FILE);
    std::remove(TEST_TEMP);

    if (!loadedOk)
    {
        cerr << "[SelfTest] Round-trip load failed.\n";
        return false;
    }

    const bool matches =
        loaded.lab == original.lab &&
        loaded.usedValMask == original.usedValMask &&
        loaded.usedDiffMask == original.usedDiffMask &&
        loaded.nodesExplored == original.nodesExplored &&
        loaded.rootVertex == original.rootVertex &&
        loaded.rootInitialDomain == original.rootInitialDomain &&
        loaded.rootValuesCompleted == original.rootValuesCompleted &&
        loaded.stack.size() == original.stack.size();

    if (!matches)
    {
        cerr << "[SelfTest] Round-tripped state does not match original.\n";
        return false;
    }

    return true;
}

// ============================================================================
// OUTPUT MUTEX
// ============================================================================

static std::mutex g_outputMutex;

// ============================================================================
// ITERATIVE DFS
// ============================================================================

static SearchResult solveIterative(
    SolverState& state
)
{
    // ------------------------------------------------------------------------
    // Asynchronous progress and checkpoint timers.
    //
    // The DFS thread never needs to track wall-clock time. A dedicated thread
    // prints progress exactly every PROGRESS_PERIOD, and another dedicated
    // thread requests a checkpoint exactly every CHECKPOINT_PERIOD. Ctrl+C /
    // SIGTERM is handled separately via g_shutdownRequested, checked on the
    // same safe-point cadence as the timer-driven checkpoint request.
    // ------------------------------------------------------------------------

    std::atomic<bool> stopThreads{false};
    std::atomic<bool> checkpointRequested{false};

    std::mutex timerMutex;
    std::condition_variable timerCV;

    struct ProgressCounters
    {
        std::atomic<uint64_t> nodes{0};
        std::atomic<int> depth{0};
        std::atomic<uint64_t> rootCompleted{0};
        std::atomic<int> rootVertex{-1};
        std::atomic<uint64_t> rootTotal{0};
    } progressCounters;

    auto updateCounters = [&]()
    {
        progressCounters.nodes.store(
            state.nodesExplored,
            std::memory_order_relaxed
        );

        progressCounters.depth.store(
            static_cast<int>(state.stack.size()),
            std::memory_order_relaxed
        );

        progressCounters.rootCompleted.store(
            state.rootValuesCompleted,
            std::memory_order_relaxed
        );

        progressCounters.rootVertex.store(
            state.rootVertex,
            std::memory_order_relaxed
        );

        progressCounters.rootTotal.store(
            static_cast<uint64_t>(
                SolverState::popcount(
                    state.rootInitialDomain
                )
            ),
            std::memory_order_relaxed
        );
    };

    std::thread progressThread([&]()
    {
        while (true)
        {
            std::unique_lock<std::mutex> lock(timerMutex);
            timerCV.wait_for(
                lock,
                PROGRESS_PERIOD,
                [&]()
                {
                    return stopThreads.load(
                        std::memory_order_relaxed
                    );
                }
            );

            if (stopThreads.load(std::memory_order_relaxed))
                break;

            const uint64_t nodes =
                progressCounters.nodes.load(
                    std::memory_order_relaxed
                );

            const int depth =
                progressCounters.depth.load(
                    std::memory_order_relaxed
                );

            const uint64_t done =
                progressCounters.rootCompleted.load(
                    std::memory_order_relaxed
                );

            const uint64_t total =
                progressCounters.rootTotal.load(
                    std::memory_order_relaxed
                );

            const int rootVertex =
                progressCounters.rootVertex.load(
                    std::memory_order_relaxed
                );

            double pct = 0.0;
            if (total > 0)
            {
                pct =
                    100.0 *
                    static_cast<double>(done) /
                    static_cast<double>(total);

                if (pct > 100.0)
                    pct = 100.0;
            }

            std::lock_guard<std::mutex> outLock(g_outputMutex);

            std::cout
                << "\n[Progress] ";

            if (
                rootVertex >= 0 &&
                rootVertex < V
            )
            {
                std::cout
                    << "Root "
                    << state.name[rootVertex]
                    << ": ";
            }
            else
            {
                std::cout
                    << "Root N/A: ";
            }

            std::cout
                << done
                << "/"
                << total
                << " completed ("
                << std::fixed
                << std::setprecision(2)
                << pct
                << "%)"
                << " | DFS depth = "
                << depth
                << " | Nodes explored = "
                << nodes
                << "\n"
                << std::flush;
        }
    });

    std::thread checkpointTimerThread([&]()
    {
        while (true)
        {
            std::unique_lock<std::mutex> lock(timerMutex);
            timerCV.wait_for(
                lock,
                CHECKPOINT_PERIOD,
                [&]()
                {
                    return stopThreads.load(
                        std::memory_order_relaxed
                    );
                }
            );

            if (stopThreads.load(std::memory_order_relaxed))
                break;

            checkpointRequested.store(
                true,
                std::memory_order_relaxed
            );
        }
    });

    class ThreadJoiner
    {
    public:
        std::atomic<bool>& stop;
        std::condition_variable& cv;
        std::thread& progress;
        std::thread& timer;

        ThreadJoiner(
            std::atomic<bool>& stop_,
            std::condition_variable& cv_,
            std::thread& progress_,
            std::thread& timer_
        )
            : stop(stop_)
            , cv(cv_)
            , progress(progress_)
            , timer(timer_)
        {
        }

        ~ThreadJoiner()
        {
            stop.store(true, std::memory_order_relaxed);
            cv.notify_all();

            if (progress.joinable())
                progress.join();

            if (timer.joinable())
                timer.join();
        }
    } threadJoiner(
        stopThreads,
        timerCV,
        progressThread,
        checkpointTimerThread
    );

    // ------------------------------------------------------------------------
    // Main DFS loop
    // ------------------------------------------------------------------------

    while (true)
    {
        // Keep the atomic progress counters fresh for the reporting thread.
        updateCounters();

        // --------------------------------------------------------------------
        // GRACEFUL SHUTDOWN REQUEST (SIGINT / SIGTERM)
        // --------------------------------------------------------------------
        // Checked at the same safe point as the timer-driven checkpoint
        // request below: the DFS state is always internally consistent here
        // (no partially-applied assignment in flight).
        // --------------------------------------------------------------------

        if (
            g_shutdownRequested.load(
                std::memory_order_relaxed
            )
        )
        {
            std::lock_guard<std::mutex> outLock(g_outputMutex);

            cout
                << "\n[Signal] Shutdown requested; saving checkpoint...\n";

            if (
                !saveCheckpointWithRetry(
                    state
                )
            )
            {
                cerr
                    << "[Checkpoint] Persistent save failed during "
                       "shutdown; aborting to avoid losing progress "
                       "silently.\n";

                return SearchResult::CheckpointFailure;
            }

            return SearchResult::Interrupted;
        }

        // --------------------------------------------------------------------
        // CHECKPOINT REQUEST
        // --------------------------------------------------------------------
        // The checkpoint timer thread only sets an atomic flag. The DFS thread
        // performs the actual checkpoint at a safe point.
        // --------------------------------------------------------------------

        if (
            checkpointRequested.exchange(
                false,
                std::memory_order_relaxed
            )
        )
        {
            std::lock_guard<std::mutex> outLock(g_outputMutex);

            if (
                !saveCheckpointWithRetry(
                    state
                )
            )
            {
                cerr
                    << "[Checkpoint] Persistent save failed after retries; "
                       "aborting search to avoid continuing "
                       "without a valid resume point.\n";

                return SearchResult::CheckpointFailure;
            }
        }

        // ====================================================================
        // NO DFS FRAME
        // ====================================================================

        if (
            state.stack.empty()
        )
        {
            if (
                state.complete()
            )
            {
                return SearchResult::Found;
            }

            int bestV;
            Bitmask bestDomain;

            if (
                !state.selectMRVWithFullCheck(
                    bestV,
                    bestDomain
                )
            )
            {
                return SearchResult::Exhausted;
            }

            if (
                bestV == -1 ||
                bestDomain == 0
            )
            {
                return SearchResult::Exhausted;
            }

            Frame root;

            root.v =
                bestV;

            root.domainMask =
                bestDomain;

            root.remainingMask =
                bestDomain;

            root.assignedValue =
                -1;

            root.setDiffMask =
                0;

            state.stack.push_back(
                root
            );

            state.rootVertex =
                bestV;

            state.rootInitialDomain =
                bestDomain;

            state.rootValuesCompleted =
                0;

            continue;
        }

        // ====================================================================
        // CURRENT FRAME
        // ====================================================================

        Frame& frame =
            state.stack.back();

        // If this frame was assigned previously, its child subtree has just
        // failed. Undo the assignment before trying the next candidate.

        if (
            frame.assignedValue != -1
        )
        {
            const bool wasRoot =
                (
                    state.stack.size() == 1 &&
                    frame.v == state.rootVertex
                );

            state.undoFrameAssignment(
                frame
            );

            if (wasRoot)
            {
                ++state.rootValuesCompleted;
            }
        }

        bool assigned = false;
        int nextV = -1;
        Bitmask nextDomain = 0;

        // ====================================================================
        // TRY REMAINING CANDIDATES
        // ====================================================================
        // A candidate is committed via assignFrame, then immediately checked
        // with a single full pass (selectMRVWithFullCheck) that both
        // (a) forward-checks every unassigned vertex globally, and
        // (b) picks the next branching variable if the assignment survives.
        // This replaces the old separate "narrow forward check" + "full MRV
        // scan" pair with one pass that does strictly more pruning and no
        // redundant work.
        // ====================================================================

        while (
            frame.remainingMask
        )
        {
            const int val =
                SolverState::ctz(
                    frame.remainingMask
                );

            frame.remainingMask &=
                frame.remainingMask - 1ULL;

            // The stored domain may be stale because deeper assignments
            // changed global masks/order constraints.
            if (
                !state.isValueLegal(
                    frame.v,
                    val
                )
            )
            {
                if (
                    state.stack.size() == 1
                )
                {
                    ++state.rootValuesCompleted;
                }

                continue;
            }

            state.assignFrame(
                frame,
                val
            );

            // One committed assignment corresponds to one actual search node.
            ++state.nodesExplored;

            int candidateV;
            Bitmask candidateDomain;

            if (
                !state.selectMRVWithFullCheck(
                    candidateV,
                    candidateDomain
                )
            )
            {
                state.undoFrameAssignment(
                    frame
                );

                if (
                    state.stack.size() == 1
                )
                {
                    ++state.rootValuesCompleted;
                }

                continue;
            }

            assigned = true;
            nextV = candidateV;
            nextDomain = candidateDomain;
            break;
        }

        // ====================================================================
        // SUCCESSFULLY ASSIGNED
        // ====================================================================

        if (assigned)
        {
            // nextV == -1 means selectMRVWithFullCheck found no unassigned
            // vertex left, i.e. the labeling is complete.
            if (
                nextV == -1
            )
            {
                return SearchResult::Found;
            }

            Frame child;

            child.v =
                nextV;

            child.domainMask =
                nextDomain;

            child.remainingMask =
                nextDomain;

            child.assignedValue =
                -1;

            child.setDiffMask =
                0;

            state.stack.push_back(
                child
            );

            continue;
        }

        // ====================================================================
        // CURRENT FRAME EXHAUSTED
        // ====================================================================

        const bool wasRoot =
            state.stack.size() == 1;

        state.popExhaustedFrame();

        if (wasRoot)
        {
            return SearchResult::Exhausted;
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
        << " Graceful Labeling Solver - Crown Graph P(7)\n"
        << " Bitmask domains + MRV + full global forward checking + symmetry breaking\n"
        << " Iterative DFS + portable resumable 30-minute checkpointing\n"
        << "======================================================================\n\n"
        << flush;

    // ------------------------------------------------------------------------
    // Install graceful-shutdown handlers before doing anything else, so a
    // Ctrl+C/SIGTERM during startup or the self-test is still caught cleanly
    // rather than killing the process mid-write.
    // ------------------------------------------------------------------------

    std::signal(SIGINT, handleShutdownSignal);
    std::signal(SIGTERM, handleShutdownSignal);

    // ------------------------------------------------------------------------
    // Self-test the checkpoint format before trusting it with a real,
    // possibly hours-long search.
    // ------------------------------------------------------------------------

    cout
        << "[Startup] Running checkpoint round-trip self-test...\n";

    if (
        !selfTestCheckpointRoundTrip()
    )
    {
        cerr
            << "[FATAL] Checkpoint self-test failed. Refusing to start, "
               "since checkpoint correctness cannot be trusted.\n";

        return EXIT_FAILURE;
    }

    cout
        << "[Startup] Checkpoint self-test passed.\n\n";

    SolverState state;

    state.buildGraph();
    state.initNames();
    state.initOrderMasks();

    // ------------------------------------------------------------------------
    // Try to resume.
    // ------------------------------------------------------------------------

    const bool resumed =
        loadCheckpoint(
            state
        );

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
        << "Fixed labels: a = 0, b7 = "
        << m
        << '\n';

    cout
        << "Symmetry: b1 < b2 < ... < b6\n\n"
        << flush;

    // ------------------------------------------------------------------------
    // Verify state before searching.
    // ------------------------------------------------------------------------

    cout
        << "Checking partial state consistency...\n";

    if (
        !state.checkPartialConsistency(
            true
        )
    )
    {
        cerr
            << "[ERROR] Initial/checkpoint state is inconsistent.\n";

        return EXIT_FAILURE;
    }

    cout
        << "State is consistent.\n\n"
        << flush;

    // ------------------------------------------------------------------------
    // Search.
    // ------------------------------------------------------------------------

    const auto t0 =
        chrono::steady_clock::now();

    const SearchResult result =
        solveIterative(
            state
        );

    const auto t1 =
        chrono::steady_clock::now();

    const double seconds =
        chrono::duration<double>(
            t1 - t0
        ).count();

    // ------------------------------------------------------------------------
    // Independent verification.
    // ------------------------------------------------------------------------

    if (
        result == SearchResult::Found
    )
    {
        if (
            !state.verifySolution()
        )
        {
            cerr
                << "[INTERNAL ERROR] Search reported a solution, "
                   "but independent verification failed.\n"
                << "[INTERNAL ERROR] The checkpoint has NOT been deleted.\n";

            cout
                << "\n"
                << "======================================================================\n"
                << "Search aborted due to an internal verification failure.\n"
                << "======================================================================\n";

            return EXIT_FAILURE;
        }

        printSolution(
            state
        );

        // Search is definitively complete.
        std::remove(
            CHECKPOINT_FILE
        );

        std::remove(
            CHECKPOINT_TEMP
        );
    }
    else if (
        result == SearchResult::Exhausted
    )
    {
        cout
            << "\n[SEARCH EXHAUSTED]\n"
            << "No graceful labeling exists under the current\n"
            << "fixed anchors and symmetry-breaking convention.\n";

        // There is nothing left to resume.
        std::remove(
            CHECKPOINT_FILE
        );

        std::remove(
            CHECKPOINT_TEMP
        );
    }
    else if (
        result == SearchResult::Interrupted
    )
    {
        cout
            << "\n[SEARCH INTERRUPTED]\n"
            << "A shutdown was requested (Ctrl+C / SIGTERM). A checkpoint "
               "was saved successfully;\n"
            << "re-run the program to resume from this point.\n";

        // The checkpoint we just saved IS the resume point; keep it.
    }
    else
    {
        cerr
            << "\n[SEARCH ABORTED]\n"
            << "The search was stopped because checkpoint "
               "persistence failed.\n"
            << "Any existing valid checkpoint has been preserved "
               "where possible.\n";

        // Do NOT delete checkpoint files here.
        return EXIT_FAILURE;
    }

    // ------------------------------------------------------------------------
    // Summary.
    // ------------------------------------------------------------------------

    const int rootTotal =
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
                ? state.name[
                    state.rootVertex
                ]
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

    cout
        << "Nodes explored: "
        << state.nodesExplored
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

    return
        (result == SearchResult::Interrupted)
            ? EXIT_SUCCESS
            : EXIT_SUCCESS;
}