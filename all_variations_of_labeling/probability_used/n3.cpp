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
// Graceful Labeling Enumerator for Crown Graph P(3)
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
// For n = 3:
//
//   V = 2n + 2 = 8 vertices
//   E = n^2 + n = 12 edges
//   Labels = 0..12
//
// A graceful labeling requires:
//
//   * all vertex labels are distinct
//   * the 12 edge differences are exactly {1,...,12}
//
// Fixed conventions:
//
//   a  = 0
//   b3 = 12
//
// Symmetry breaking:
//
//   b1 < b2 < b3
//
// Since b3 = 12:
//
//   b1 < b2 < 12
//
// The program exhaustively enumerates every graceful labeling
// satisfying these conventions.
//
// Every solution is:
//   1. independently verified
//   2. printed to the terminal
//   3. saved to solutions_n3.txt
//
// The output file is overwritten at the beginning of every run.
//
// ============================================================

// ------------------------------------------------------------
// Problem constants
// ------------------------------------------------------------

static constexpr int N = 3;
static constexpr int M = N * N + N;       // 12
static constexpr int V = 2 * N + 2;       // 8
static constexpr int LABEL_COUNT = M + 1; // 13

using Bitmask = uint64_t;

static_assert(LABEL_COUNT <= 64);

// ------------------------------------------------------------
// Output file
// ------------------------------------------------------------

static constexpr const char* OUTPUT_FILE = "solutions_n3.txt";

// ------------------------------------------------------------
// Vertex numbering
//
//   0       = a
//   1..3    = b1,b2,b3
//   4..6    = c1,c2,c3
//   7       = d
// ------------------------------------------------------------

static constexpr int A = 0;
static constexpr int D = 2 * N + 1;

// ------------------------------------------------------------
// Masks
// ------------------------------------------------------------

// Bits 0..12.
static constexpr Bitmask ALL_LABELS =
    (Bitmask(1) << LABEL_COUNT) - 1;

// Bits 1..12.
// Difference 0 is never allowed.
static constexpr Bitmask ALL_DIFFS =
    ALL_LABELS & ~Bitmask(1);

// ------------------------------------------------------------
// Graph
// ------------------------------------------------------------

static vector<vector<int>> adj(V);
static vector<string> nameOf(V);

// ------------------------------------------------------------
// Current search state
// ------------------------------------------------------------

// -1 means unassigned.
static array<int, V> label{};

// Labels currently used.
static Bitmask usedLabels = 0;

// Edge differences currently used.
static Bitmask usedDiffs = 0;

// Number of complete solutions found.
static uint64_t solutionCount = 0;

// Output file.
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
// Build P(3)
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
//   b1 < b2 < b3
//
// b3 is fixed at 12.
//
// For b1:
//   b1 must be less than b2 if b2 is assigned.
//   b1 must be less than b3.
//
// For b2:
//   b2 must be greater than b1 if b1 is assigned.
//   b2 must be less than b3.
//
// For b3:
//   b3 must be greater than b1 and b2.
//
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

        return true;
    }

    // b2
    if (v == 2)
    {
        if (label[1] != -1 && value <= label[1])
            return false;

        if (label[3] != -1 && value >= label[3])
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

        return true;
    }

    return true;
}

// ------------------------------------------------------------
// Check whether assigning value to vertex v is legal.
//
// Checks:
//
//   1. value is in 0..12
//   2. value has not already been used
//   3. b1 < b2 < b3
//   4. newly generated differences are in 1..12
//   5. differences are not already used
//   6. differences generated by this assignment are distinct
// ------------------------------------------------------------

static bool isLegalAssignment(int v, int value)
{
    if (value < 0 || value > M)
        return false;

    Bitmask valueBit = Bitmask(1) << value;

    if (usedLabels & valueBit)
        return false;

    // Enforce b1 < b2 < b3.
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

        // Two edges created by this assignment cannot have
        // the same difference.
        if (newDiffs & diffBit)
            return false;

        newDiffs |= diffBit;
    }

    return true;
}

// ------------------------------------------------------------
// Calculate differences introduced by an assignment.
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
// Compute domain of a vertex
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
// Ties are broken by higher degree.
//
// Returns false if an unassigned vertex has an empty domain.
// Returns true otherwise.
//
// If bestVertex == -1, all vertices are assigned.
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

        // Current partial labeling is impossible.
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
// Check completeness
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
// Recomputes all edge differences from scratch.
//
// This does not trust the incremental search state.
// ------------------------------------------------------------

static bool verifySolution()
{
    // --------------------------------------------------------
    // Fixed conventions
    // --------------------------------------------------------

    if (label[A] != 0)
        return false;

    if (label[3] != M)
        return false;

    // --------------------------------------------------------
    // Symmetry breaking
    // --------------------------------------------------------

    if (!(label[1] < label[2] &&
          label[2] < label[3]))
    {
        return false;
    }

    // --------------------------------------------------------
    // All vertex labels must be distinct.
    //
    // Note:
    // There are 8 vertices and 13 possible labels, so the
    // vertex labels do NOT need to contain every value 0..12.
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
    // Recompute every edge difference.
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

    // P(3) has exactly 12 edges.
    if (edgeCount != M)
        return false;

    // The edge differences must be exactly 1..12.
    if (diffMask != ALL_DIFFS)
        return false;

    return true;
}

// ------------------------------------------------------------
// Write a solution to the output file.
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
// Print a solution to the terminal.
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
//
// Both terminal and file output happen here.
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
    // Complete labeling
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
    // Try every candidate in the domain.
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
    cout << "Graceful Labeling Enumerator - Crown Graph P(3)\n";
    cout << "============================================================\n\n";

    cout << "n              = " << N << '\n';
    cout << "vertices       = " << V << '\n';
    cout << "edges          = " << M << '\n';
    cout << "label range    = 0.." << M << '\n';
    cout << "required diffs = 1.." << M << "\n\n";

    cout << "Fixed conventions:\n";
    cout << "  a  = 0\n";
    cout << "  b3 = " << M << "\n\n";

    cout << "Symmetry breaking:\n";
    cout << "  b1 < b2 < b3\n\n";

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
    // Build graph and names.
    // --------------------------------------------------------

    buildGraph();
    initNames();

    printInfo();

    // --------------------------------------------------------
    // Open output file.
    //
    // ios::trunc means the previous file is completely
    // overwritten on every run.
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
    output << "Graceful Labelings of Crown Graph P(3)\n";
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
    output << "  b3 = " << M << "\n\n";

    output << "Symmetry breaking:\n";
    output << "  b1 < b2 < b3\n\n";

    output.flush();

    // --------------------------------------------------------
    // Initialize state.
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
    // b3 = 12
    // --------------------------------------------------------

    label[3] = M;
    usedLabels |= Bitmask(1) << M;

    // --------------------------------------------------------
    // Edge a--b3 gives difference 12.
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
    // Final terminal summary.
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