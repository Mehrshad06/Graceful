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
// Graceful Labeling Enumerator for Crown Graph P(4)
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
// For n = 4:
//
//   V = 2n + 2 = 10 vertices
//   E = n^2 + n = 20 edges
//   Labels = 0..20
//
// A graceful labeling requires:
//
//   * all vertex labels are distinct
//   * the 20 edge differences are exactly {1,...,20}
//
// Fixed conventions:
//
//   a  = 0
//   b4 = 20
//
// Symmetry breaking:
//
//   b1 < b2 < b3 < b4
//
// Since b4 = 20:
//
//   b1 < b2 < b3 < 20
//
// Every valid labeling satisfying these conditions is generated.
//
// Every solution is:
//   1. independently verified
//   2. printed to the terminal
//   3. saved to solutions_n4.txt
//
// The output file is overwritten at the beginning of each run.
//
// ============================================================

// ------------------------------------------------------------
// Problem constants
// ------------------------------------------------------------

static constexpr int N = 4;
static constexpr int M = N * N + N;       // 20
static constexpr int V = 2 * N + 2;       // 10
static constexpr int LABEL_COUNT = M + 1; // 21

using Bitmask = uint64_t;

static_assert(LABEL_COUNT <= 64);

// ------------------------------------------------------------
// Output file
// ------------------------------------------------------------

static constexpr const char* OUTPUT_FILE = "solutions_n4.txt";

// ------------------------------------------------------------
// Vertex numbering
//
//   0       = a
//   1..4    = b1,b2,b3,b4
//   5..8    = c1,c2,c3,c4
//   9       = d
// ------------------------------------------------------------

static constexpr int A = 0;
static constexpr int D = 2 * N + 1;

// ------------------------------------------------------------
// Masks
// ------------------------------------------------------------

// Bits 0..20.
static constexpr Bitmask ALL_LABELS =
    (Bitmask(1) << LABEL_COUNT) - 1;

// Bits 1..20.
// Difference 0 is never allowed.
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

// Number of solutions found.
static uint64_t solutionCount = 0;

// Output stream.
static ofstream output;

// ------------------------------------------------------------
// Bit utility
// ------------------------------------------------------------

static inline int ctz(Bitmask x)
{
    return std::countr_zero(x);
}

// ------------------------------------------------------------
// Add an undirected edge
// ------------------------------------------------------------

static void addEdge(int u, int v)
{
    adj[u].push_back(v);
    adj[v].push_back(u);
}

// ------------------------------------------------------------
// Build P(4)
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
// Check b-ordering:
//
//   b1 < b2 < b3 < b4
//
// b4 is fixed at 20.
//
// This is imposed during the search.
// ------------------------------------------------------------

static bool satisfiesBOrdering(int v, int value)
{
    // b1
    if (v == 1)
    {
        if (label[2] != -1 && value >= label[2])
            return false;

        if (label[3] != -1 && value >= label[3])
            return false;

        if (label[4] != -1 && value >= label[4])
            return false;

        return true;
    }

    // b2
    if (v == 2)
    {
        if (label[1] != -1 && value <= label[1])
            return false;

        if (label[3] != -1 && value >= label[3])
            return false;

        if (label[4] != -1 && value >= label[4])
            return false;

        return true;
    }

    // b3
    if (v == 3)
    {
        if (label[1] != -1 && value <= label[1])
            return false;

        if (label[2] != -1 && value <= label[2])
            return false;

        if (label[4] != -1 && value >= label[4])
            return false;

        return true;
    }

    // b4
    if (v == 4)
    {
        if (label[1] != -1 && value <= label[1])
            return false;

        if (label[2] != -1 && value <= label[2])
            return false;

        if (label[3] != -1 && value <= label[3])
            return false;

        return true;
    }

    return true;
}

// ------------------------------------------------------------
// Check whether assigning value to vertex v is legal.
//
// Checks:
//
//   1. value is in 0..20
//   2. value is unused
//   3. b1 < b2 < b3 < b4
//   4. all newly generated differences are 1..20
//   5. no difference is already used
//   6. newly generated differences are distinct
// ------------------------------------------------------------

static bool isLegalAssignment(int v, int value)
{
    if (value < 0 || value > M)
        return false;

    Bitmask valueBit = Bitmask(1) << value;

    if (usedLabels & valueBit)
        return false;

    // Enforce b-ordering.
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

        // Difference already used elsewhere.
        if (usedDiffs & diffBit)
            return false;

        // Two edges introduced by this assignment cannot have
        // the same difference.
        if (newDiffs & diffBit)
            return false;

        newDiffs |= diffBit;
    }

    return true;
}

// ------------------------------------------------------------
// Calculate differences introduced by assigning value to v.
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
// Assign a value
// ------------------------------------------------------------

static void assignValue(int v, int value)
{
    Bitmask valueBit = Bitmask(1) << value;
    Bitmask diffMask = differencesForAssignment(v, value);

    label[v] = value;

    usedLabels |= valueBit;
    usedDiffs |= diffMask;
}

// ------------------------------------------------------------
// Undo a value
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
// Compute current domain of a vertex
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
// MRV vertex selection
//
// Select the unassigned vertex with the smallest domain.
//
// Ties are broken by larger degree.
//
// Returns false if an unassigned vertex has an empty domain.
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

        // Dead state.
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

    // No unassigned vertices.
    if (bestVertex == -1)
        return true;

    return true;
}

// ------------------------------------------------------------
// Check whether all vertices are assigned.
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
// Independent final verification
//
// Recomputes all constraints from scratch.
// ------------------------------------------------------------

static bool verifySolution()
{
    // --------------------------------------------------------
    // Fixed conventions.
    // --------------------------------------------------------

    if (label[A] != 0)
        return false;

    if (label[4] != M)
        return false;

    // --------------------------------------------------------
    // Symmetry breaking.
    // --------------------------------------------------------

    if (!(label[1] < label[2] &&
          label[2] < label[3] &&
          label[3] < label[4]))
    {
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
            // Each undirected edge is counted once.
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

    // P(4) has exactly 20 edges.
    if (edgeCount != M)
        return false;

    // The differences must be exactly 1..20.
    if (diffMask != ALL_DIFFS)
        return false;

    return true;
}

// ------------------------------------------------------------
// Write one solution to the text file.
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
               << setw(2) << left << nameOf[v]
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
                   << setw(2) << left << nameOf[u]
                   << " -- "
                   << setw(2) << left << nameOf[v]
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
// Print one solution to terminal.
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
             << setw(2) << left << nameOf[v]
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
                 << setw(2) << left << nameOf[u]
                 << " -- "
                 << setw(2) << left << nameOf[v]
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
// Recursive exhaustive enumeration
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
    // Select next vertex using MRV.
    // --------------------------------------------------------

    int v;
    Bitmask domain;

    if (!selectNextVertex(v, domain))
        return;

    // --------------------------------------------------------
    // Try every candidate.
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
// Print configuration
// ------------------------------------------------------------

static void printInfo()
{
    cout << "============================================================\n";
    cout << "Graceful Labeling Enumerator - Crown Graph P(4)\n";
    cout << "============================================================\n\n";

    cout << "n              = " << N << '\n';
    cout << "vertices       = " << V << '\n';
    cout << "edges          = " << M << '\n';
    cout << "label range    = 0.." << M << '\n';
    cout << "required diffs = 1.." << M << "\n\n";

    cout << "Fixed conventions:\n";
    cout << "  a  = 0\n";
    cout << "  b4 = " << M << "\n\n";

    cout << "Symmetry breaking:\n";
    cout << "  b1 < b2 < b3 < b4\n\n";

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
    // ios::trunc guarantees that every run starts with a
    // completely fresh output file.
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
    output << "Graceful Labelings of Crown Graph P(4)\n";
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
    output << "  b4 = " << M << "\n\n";

    output << "Symmetry breaking:\n";
    output << "  b1 < b2 < b3 < b4\n\n";

    output.flush();

    // --------------------------------------------------------
    // Initialize search state.
    // --------------------------------------------------------

    label.fill(-1);
    usedLabels = 0;
    usedDiffs = 0;
    solutionCount = 0;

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
    // b4 = 20
    // --------------------------------------------------------

    label[4] = M;
    usedLabels |= Bitmask(1) << M;

    // --------------------------------------------------------
    // Edge a--b4 gives difference 20.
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
         << "\n\n";

    cout << "All solutions were saved to:\n";
    cout << "  " << OUTPUT_FILE << "\n\n";

    return 0;
}
