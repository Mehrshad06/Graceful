#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

// ============================================================
// Graceful Labeling Enumerator for Crown Graph P(5)
// ============================================================
//
// Graph P(n):
//
//   Vertices:
//       a
//       b1, b2, ..., bn
//       c1, c2, ..., cn
//       d
//
//   Edges:
//       a -- b_i
//       b_i -- c_j    for i != j
//       c_j -- d
//
// For n = 5:
//
//   V = 2n + 2 = 12 vertices
//   E = n^2 + n = 30 edges
//   Labels = 0..30
//
// A graceful labeling requires:
//
//   * all vertex labels are distinct
//   * the 30 edge differences are exactly {1,...,30}
//
// Fixed conventions:
//
//   a  = 0
//   b5 = 30
//
// Symmetry breaking:
//
//   b1 < b2 < b3 < b4 < b5
//
// Since b5 = 30:
//
//   b1 < b2 < b3 < b4 < 30
//
// Every valid labeling satisfying these conditions is generated.
//
// Every solution is:
//   1. independently verified
//   2. printed to the terminal
//   3. saved to solutions_n5.txt
//
// The output file is overwritten at the beginning of each run.
//
// Search strategy:
//
//   * 64-bit bitmasks for used labels/differences
//   * MRV (Minimum Remaining Values)
//   * degree tie-breaking
//   * global forward checking through MRV
//   * exhaustive DFS
//
// ============================================================

// ------------------------------------------------------------
// Problem constants
// ------------------------------------------------------------

static constexpr int N = 5;
static constexpr int M = N * N + N;       // 30
static constexpr int V = 2 * N + 2;       // 12
static constexpr int LABEL_COUNT = M + 1; // 31

using Bitmask = uint64_t;

static_assert(LABEL_COUNT <= 64);

// ------------------------------------------------------------
// Output file
// ------------------------------------------------------------

static constexpr const char* OUTPUT_FILE = "solutions_n5.txt";

// ------------------------------------------------------------
// Vertex numbering
//
//   0       = a
//   1..5    = b1,b2,b3,b4,b5
//   6..10   = c1,c2,c3,c4,c5
//   11      = d
// ------------------------------------------------------------

static constexpr int A = 0;
static constexpr int D = 2 * N + 1;

// ------------------------------------------------------------
// Masks
// ------------------------------------------------------------

// Bits 0..30.
static constexpr Bitmask ALL_LABELS =
    (Bitmask(1) << LABEL_COUNT) - 1;

// Bits 1..30.
// Difference 0 is forbidden.
static constexpr Bitmask ALL_DIFFS =
    ALL_LABELS & ~Bitmask(1);

// ------------------------------------------------------------
// Graph
// ------------------------------------------------------------

static vector<vector<int>> adj(V);
static vector<string> nameOf(V);

// ------------------------------------------------------------
// Search state
// ------------------------------------------------------------

// -1 means unassigned.
static array<int, V> label{};

// Labels currently used.
static Bitmask usedLabels = 0;

// Edge differences currently used.
static Bitmask usedDiffs = 0;

// Number of complete solutions.
static uint64_t solutionCount = 0;

// Number of search assignments.
static uint64_t nodesExplored = 0;

// Output stream.
static ofstream output;

// ------------------------------------------------------------
// Bit utilities
// ------------------------------------------------------------

static inline int ctz(Bitmask x)
{
    return std::countr_zero(x);
}

// ------------------------------------------------------------
// Add undirected edge
// ------------------------------------------------------------

static void addEdge(int u, int v)
{
    adj[u].push_back(v);
    adj[v].push_back(u);
}

// ------------------------------------------------------------
// Build crown graph P(5)
// ------------------------------------------------------------

static void buildGraph()
{
    for (auto& v : adj)
        v.clear();

    // a -- b_i
    for (int i = 1; i <= N; ++i)
        addEdge(A, i);

    // b_i -- c_j for i != j
    for (int i = 1; i <= N; ++i)
    {
        for (int j = 1; j <= N; ++j)
        {
            if (i != j)
                addEdge(i, N + j);
        }
    }

    // c_j -- d
    for (int j = 1; j <= N; ++j)
        addEdge(N + j, D);
}

// ------------------------------------------------------------
// Initialize vertex names
// ------------------------------------------------------------

static void initNames()
{
    nameOf[A] = "a";

    for (int i = 1; i <= N; ++i)
        nameOf[i] = "b" + to_string(i);

    for (int i = 1; i <= N; ++i)
        nameOf[N + i] = "c" + to_string(i);

    nameOf[D] = "d";
}

// ------------------------------------------------------------
// Check b-ordering.
//
// Required:
//
//   b1 < b2 < b3 < b4 < b5
//
// b5 is fixed at 30.
//
// This is enforced during search.
// ------------------------------------------------------------

static bool satisfiesBOrdering(int v, int value)
{
    // Only b1..b5 are subject to this ordering.

    if (v < 1 || v > N)
        return true;

    // Every earlier b must be smaller.
    for (int i = 1; i < v; ++i)
    {
        if (label[i] != -1 && value <= label[i])
            return false;
    }

    // Every later already-assigned b must be larger.
    for (int i = v + 1; i <= N; ++i)
    {
        if (label[i] != -1 && value >= label[i])
            return false;
    }

    return true;
}

// ------------------------------------------------------------
// Check whether assigning value to vertex v is legal.
//
// Checks:
//
//   1. value in 0..30
//   2. value unused
//   3. b1 < b2 < b3 < b4 < b5
//   4. every new edge difference is 1..30
//   5. no new difference is already used
//   6. no two newly created edges have the same difference
// ------------------------------------------------------------

static bool isLegalAssignment(int v, int value)
{
    if (value < 0 || value > M)
        return false;

    Bitmask valueBit = Bitmask(1) << value;

    if (usedLabels & valueBit)
        return false;

    // Enforce b ordering.
    if (!satisfiesBOrdering(v, value))
        return false;

    Bitmask newDiffs = 0;

    for (int u : adj[v])
    {
        if (label[u] == -1)
            continue;

        int diff = abs(value - label[u]);

        if (diff < 1 || diff > M)
            return false;

        Bitmask diffBit = Bitmask(1) << diff;

        // Difference already used by another edge.
        if (usedDiffs & diffBit)
            return false;

        // Duplicate difference generated by this assignment.
        if (newDiffs & diffBit)
            return false;

        newDiffs |= diffBit;
    }

    return true;
}

// ------------------------------------------------------------
// Calculate differences introduced by assignment.
// ------------------------------------------------------------

static Bitmask differencesForAssignment(int v, int value)
{
    Bitmask result = 0;

    for (int u : adj[v])
    {
        if (label[u] == -1)
            continue;

        int diff = abs(value - label[u]);

        result |= Bitmask(1) << diff;
    }

    return result;
}

// ------------------------------------------------------------
// Assign
// ------------------------------------------------------------

static void assignValue(int v, int value)
{
    Bitmask valueBit = Bitmask(1) << value;
    Bitmask diffMask = differencesForAssignment(v, value);

    label[v] = value;

    usedLabels |= valueBit;
    usedDiffs |= diffMask;

    ++nodesExplored;
}

// ------------------------------------------------------------
// Undo
// ------------------------------------------------------------

static void undoValue(int v, int value)
{
    Bitmask valueBit = Bitmask(1) << value;
    Bitmask diffMask = differencesForAssignment(v, value);

    label[v] = -1;

    usedLabels &= ~valueBit;
    usedDiffs &= ~diffMask;
}

// ------------------------------------------------------------
// Compute current domain of vertex v.
// ------------------------------------------------------------

static Bitmask computeDomain(int v)
{
    if (label[v] != -1)
        return 0;

    Bitmask available = ALL_LABELS & ~usedLabels;
    Bitmask domain = 0;

    while (available)
    {
        Bitmask bit = available & -available;
        available &= available - 1;

        int value = ctz(bit);

        if (isLegalAssignment(v, value))
            domain |= bit;
    }

    return domain;
}

// ------------------------------------------------------------
// MRV selection.
//
// The vertex with the smallest legal domain is selected.
//
// Tie-breaking:
//   higher graph degree first.
//
// This performs global forward checking because domains for
// every unassigned vertex are recomputed after every assignment.
// ------------------------------------------------------------

static bool selectNextVertex(int& bestVertex, Bitmask& bestDomain)
{
    bestVertex = -1;
    bestDomain = 0;

    int bestDomainSize = 100000;
    int bestDegree = -1;

    for (int v = 0; v < V; ++v)
    {
        if (label[v] != -1)
            continue;

        Bitmask domain = computeDomain(v);
        int domainSize = std::popcount(domain);

        // Empty domain means this state cannot lead to a
        // graceful labeling.
        if (domainSize == 0)
        {
            bestVertex = v;
            bestDomain = 0;
            return false;
        }

        int degree = static_cast<int>(adj[v].size());

        if (domainSize < bestDomainSize ||
            (domainSize == bestDomainSize &&
             degree > bestDegree))
        {
            bestDomainSize = domainSize;
            bestDegree = degree;
            bestVertex = v;
            bestDomain = domain;
        }
    }

    // All vertices assigned.
    if (bestVertex == -1)
        return true;

    return true;
}

// ------------------------------------------------------------
// Complete?
// ------------------------------------------------------------

static bool complete()
{
    for (int v = 0; v < V; ++v)
    {
        if (label[v] == -1)
            return false;
    }

    return true;
}

// ------------------------------------------------------------
// Independent final verification.
//
// Recomputes everything from the actual graph and labeling.
// ------------------------------------------------------------

static bool verifySolution()
{
    // --------------------------------------------------------
    // Fixed anchors.
    // --------------------------------------------------------

    if (label[A] != 0)
        return false;

    if (label[N] != M)
        return false;

    // --------------------------------------------------------
    // b1 < b2 < b3 < b4 < b5.
    // --------------------------------------------------------

    for (int i = 1; i < N; ++i)
    {
        if (label[i] >= label[i + 1])
            return false;
    }

    // --------------------------------------------------------
    // All vertex labels must be distinct.
    // --------------------------------------------------------

    Bitmask labelMask = 0;

    for (int v = 0; v < V; ++v)
    {
        if (label[v] < 0 || label[v] > M)
            return false;

        Bitmask bit = Bitmask(1) << label[v];

        if (labelMask & bit)
            return false;

        labelMask |= bit;
    }

    // --------------------------------------------------------
    // Recompute all edge differences.
    // --------------------------------------------------------

    Bitmask diffMask = 0;
    int edgeCount = 0;

    for (int u = 0; u < V; ++u)
    {
        for (int v : adj[u])
        {
            // Count each undirected edge exactly once.
            if (u >= v)
                continue;

            ++edgeCount;

            int diff = abs(label[u] - label[v]);

            if (diff < 1 || diff > M)
                return false;

            Bitmask bit = Bitmask(1) << diff;

            // Duplicate difference.
            if (diffMask & bit)
                return false;

            diffMask |= bit;
        }
    }

    // P(5) has 30 edges.
    if (edgeCount != M)
        return false;

    // Every difference 1..30 must occur exactly once.
    if (diffMask != ALL_DIFFS)
        return false;

    return true;
}

// ------------------------------------------------------------
// Write solution to text file.
// ------------------------------------------------------------

static void writeSolutionToFile()
{
    output << "\n";
    output << "============================================================\n";
    output << "Solution #" << solutionCount << "\n";
    output << "============================================================\n";

    output << "\nVertex labels:\n\n";

    for (int v = 0; v < V; ++v)
    {
        output << "  "
               << setw(3) << left << nameOf[v]
               << " = "
               << right << setw(2) << label[v]
               << '\n';
    }

    output << "\nEdge differences:\n\n";

    for (int u = 0; u < V; ++u)
    {
        for (int v : adj[u])
        {
            if (u >= v)
                continue;

            int diff = abs(label[u] - label[v]);

            output << "  "
                   << setw(3) << left << nameOf[u]
                   << " -- "
                   << setw(3) << left << nameOf[v]
                   << "    |"
                   << label[u]
                   << " - "
                   << label[v]
                   << "| = "
                   << diff
                   << '\n';
        }
    }

    output << "\nDifferences:\n  ";

    for (int d = 1; d <= M; ++d)
    {
        output << d;

        if (d != M)
            output << ' ';
    }

    output << "\n";
    output << '\n';

    output.flush();
}

// ------------------------------------------------------------
// Print solution to terminal.
// ------------------------------------------------------------

static void printSolution()
{
    cout << "\n";
    cout << "============================================================\n";
    cout << "Solution #" << solutionCount << "\n";
    cout << "============================================================\n";

    cout << "\nVertex labels:\n\n";

    for (int v = 0; v < V; ++v)
    {
        cout << "  "
             << setw(3) << left << nameOf[v]
             << " = "
             << right << setw(2) << label[v]
             << '\n';
    }

    cout << "\nEdge differences:\n\n";

    for (int u = 0; u < V; ++u)
    {
        for (int v : adj[u])
        {
            if (u >= v)
                continue;

            int diff = abs(label[u] - label[v]);

            cout << "  "
                 << setw(3) << left << nameOf[u]
                 << " -- "
                 << setw(3) << left << nameOf[v]
                 << "    |"
                 << label[u]
                 << " - "
                 << label[v]
                 << "| = "
                 << diff
                 << '\n';
        }
    }

    cout << "\nDifferences:\n  ";

    for (int d = 1; d <= M; ++d)
    {
        cout << d;

        if (d != M)
            cout << ' ';
    }

    cout << "\n";
}

// ------------------------------------------------------------
// Record a verified solution.
// ------------------------------------------------------------

static void recordSolution()
{
    ++solutionCount;

    printSolution();
    writeSolutionToFile();
}

// ------------------------------------------------------------
// Exhaustive DFS
// ------------------------------------------------------------

static void enumerateSolutions()
{
    // --------------------------------------------------------
    // Complete labeling.
    // --------------------------------------------------------

    if (complete())
    {
        if (verifySolution())
            recordSolution();

        return;
    }

    // --------------------------------------------------------
    // MRV selection.
    // --------------------------------------------------------

    int v;
    Bitmask domain;

    if (!selectNextVertex(v, domain))
        return;

    // --------------------------------------------------------
    // Enumerate every candidate.
    // --------------------------------------------------------

    Bitmask remaining = domain;

    while (remaining)
    {
        Bitmask bit = remaining & -remaining;
        remaining &= remaining - 1;

        int value = ctz(bit);

        // Defensive recheck.
        if (!isLegalAssignment(v, value))
            continue;

        assignValue(v, value);

        enumerateSolutions();

        undoValue(v, value);
    }
}

// ------------------------------------------------------------
// Print configuration.
// ------------------------------------------------------------

static void printInfo()
{
    cout << "============================================================\n";
    cout << "Graceful Labeling Enumerator - Crown Graph P(5)\n";
    cout << "============================================================\n\n";

    cout << "n              = " << N << '\n';
    cout << "vertices       = " << V << '\n';
    cout << "edges          = " << M << '\n';
    cout << "label range    = 0.." << M << '\n';
    cout << "required diffs = 1.." << M << "\n\n";

    cout << "Fixed conventions:\n";
    cout << "  a  = 0\n";
    cout << "  b5 = " << M << "\n\n";

    cout << "Symmetry breaking:\n";
    cout << "  b1 < b2 < b3 < b4 < b5\n\n";

    cout << "Search:\n";
    cout << "  64-bit bitmasks\n";
    cout << "  MRV vertex selection\n";
    cout << "  Global forward checking\n";
    cout << "  Exhaustive enumeration\n\n";

    cout << "Output file:\n";
    cout << "  " << OUTPUT_FILE << "\n\n";
}

// ------------------------------------------------------------
// Main
// ------------------------------------------------------------

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // --------------------------------------------------------
    // Build graph.
    // --------------------------------------------------------

    buildGraph();
    initNames();

    printInfo();

    // --------------------------------------------------------
    // Open output file.
    //
    // ios::trunc overwrites the previous file.
    // --------------------------------------------------------

    output.open(OUTPUT_FILE, ios::out | ios::trunc);

    if (!output.is_open())
    {
        cerr << "ERROR: Could not open output file: "
             << OUTPUT_FILE << '\n';

        return 1;
    }

    // --------------------------------------------------------
    // Write file header.
    // --------------------------------------------------------

    output << "============================================================\n";
    output << "Graceful Labelings of Crown Graph P(5)\n";
    output << "============================================================\n\n";

    output << "Parameters:\n";
    output << "  n = " << N << '\n';
    output << "  m = " << M << '\n';
    output << "  vertices = " << V << '\n';
    output << "  edges = " << M << '\n';
    output << "  label range = 0.." << M << '\n';
    output << "  required edge differences = 1.." << M << '\n\n';

    output << "Fixed conventions:\n";
    output << "  a = 0\n";
    output << "  b5 = " << M << "\n\n";

    output << "Symmetry breaking:\n";
    output << "  b1 < b2 < b3 < b4 < b5\n\n";

    output.flush();

    // --------------------------------------------------------
    // Initialize search state.
    // --------------------------------------------------------

    label.fill(-1);
    usedLabels = 0;
    usedDiffs = 0;
    solutionCount = 0;
    nodesExplored = 0;

    // --------------------------------------------------------
    // Fixed anchor:
    //
    // a = 0
    // --------------------------------------------------------

    label[A] = 0;
    usedLabels |= Bitmask(1) << 0;

    // --------------------------------------------------------
    // Fixed anchor:
    //
    // b5 = 30
    // --------------------------------------------------------

    label[N] = M;
    usedLabels |= Bitmask(1) << M;

    // --------------------------------------------------------
    // Edge a--b5 gives difference 30.
    // --------------------------------------------------------

    usedDiffs |= Bitmask(1) << M;

    // --------------------------------------------------------
    // Start exhaustive enumeration.
    // --------------------------------------------------------

    cout << "Starting exhaustive enumeration...\n";
    cout << "Results are being saved to "
         << OUTPUT_FILE << "\n\n";

    enumerateSolutions();

    // --------------------------------------------------------
    // Write final summary to file.
    // --------------------------------------------------------

    output << "============================================================\n";
    output << "Enumeration finished\n";
    output << "============================================================\n\n";

    output << "Total graceful labelings found: "
           << solutionCount
           << "\n";

    output << "Search assignments explored: "
           << nodesExplored
           << "\n";

    output.close();

    // --------------------------------------------------------
    // Terminal summary.
    // --------------------------------------------------------

    cout << "\n";
    cout << "============================================================\n";
    cout << "Enumeration finished\n";
    cout << "============================================================\n\n";

    cout << "Total graceful labelings found: "
         << solutionCount
         << "\n";

    cout << "Search assignments explored: "
         << nodesExplored
         << "\n\n";

    cout << "All solutions were saved to:\n";
    cout << "  " << OUTPUT_FILE << "\n\n";

    return 0;
}
