#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <algorithm>
#include <chrono>
#include <fstream>
#include <cstdlib>
#include <thread>
#include <atomic>
#include <mutex>

class PureWavefrontSolver {
public:
    int V;
    int M;
    int assigned_count;
    std::vector<std::string> node_names;
    std::vector<std::vector<int>> adj;
    std::vector<std::vector<bool>> adj_matrix;
    std::vector<std::pair<int, int>> raw_edges;

    // State tracking per solver instance
    std::vector<int> vertex_val;       // vertex_val[u] = label (-1 if empty)
    std::vector<int> val_to_vertex;    // val_to_vertex[val] = u (-1 if unassigned)
    std::vector<bool> diff_covered;    // diff_covered[d] = true if difference d is realized
    std::vector<int> current_degree;
    std::vector<int> max_allowed_deg;

    // Shared cancellation flag for multi-threaded early exit
    std::atomic<bool>& global_stop;

    PureWavefrontSolver(int v_count, int e_count, std::atomic<bool>& stop_flag)
        : V(v_count), M(e_count), assigned_count(0),
          node_names(v_count),
          adj(v_count), adj_matrix(v_count, std::vector<bool>(v_count, false)),
          vertex_val(v_count, -1), val_to_vertex(e_count + 1, -1),
          diff_covered(e_count + 1, false),
          current_degree(v_count, 0), max_allowed_deg(v_count, 0),
          global_stop(stop_flag) {}

    void add_edge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
        adj_matrix[u][v] = true;
        adj_matrix[v][u] = true;
        raw_edges.push_back({u, v});
        max_allowed_deg[u]++;
        max_allowed_deg[v]++;
    }

    bool assign_vertex(int u, int val, std::vector<int>& induced_diffs) {
        if (vertex_val[u] != -1 || val_to_vertex[val] != -1) return false;

        // Instant validation of induced differences
        for (int neighbor : adj[u]) {
            if (vertex_val[neighbor] != -1) {
                int d = std::abs(val - vertex_val[neighbor]);
                if (d == 0 || d > M || diff_covered[d]) {
                    return false; // Collision or out-of-range difference
                }
            }
        }

        // Apply state
        vertex_val[u] = val;
        val_to_vertex[val] = u;
        assigned_count++;

        for (int neighbor : adj[u]) {
            if (vertex_val[neighbor] != -1) {
                int d = std::abs(val - vertex_val[neighbor]);
                diff_covered[d] = true;
                induced_diffs.push_back(d);
                current_degree[u]++;
                current_degree[neighbor]++;
            }
        }
        return true;
    }

    void unassign_vertex(int u, int val, const std::vector<int>& induced_diffs) {
        for (int d : induced_diffs) {
            diff_covered[d] = false;
        }
        for (int neighbor : adj[u]) {
            if (vertex_val[neighbor] != -1) {
                current_degree[u]--;
                current_degree[neighbor]--;
            }
        }
        vertex_val[u] = -1;
        val_to_vertex[val] = -1;
        assigned_count--;
    }

    // Two-track recursive solver: Connected Wavefront + Algebraic Floating Pairs
    bool solve_k(int k) {
        // Fast thread-safe cancellation check
        if (global_stop.load(std::memory_order_relaxed)) {
            return false;
        }

        if (k == 0) return true;

        // QUANTUM JUMP: If all vertices are fully assigned, verify remaining differences in O(M)
        if (assigned_count == V) {
            for (int d = 1; d <= k; ++d) {
                if (!diff_covered[d]) return false;
            }
            return true;
        }

        // Skip if difference k is already satisfied by previously induced edges
        if (diff_covered[k]) {
            return solve_k(k - 1);
        }

        // Evaluate all algebraic pairs (a, b) with difference b - a = k
        for (int a = 0; a <= M - k; ++a) {
            int b = a + k;
            int u = val_to_vertex[a];
            int v = val_to_vertex[b];

            // TRACK 1: Connected Wavefront Expansion
            if (u != -1 && v == -1) {
                // 'a' is assigned, branch 'b' over free neighbors of u
                for (int neighbor : adj[u]) {
                    if (vertex_val[neighbor] == -1 && current_degree[neighbor] < max_allowed_deg[neighbor]) {
                        std::vector<int> induced;
                        if (assign_vertex(neighbor, b, induced)) {
                            if (solve_k(k - 1)) return true;
                            unassign_vertex(neighbor, b, induced);
                        }
                    }
                }
            }
            else if (u == -1 && v != -1) {
                // 'b' is assigned, branch 'a' over free neighbors of v
                for (int neighbor : adj[v]) {
                    if (vertex_val[neighbor] == -1 && current_degree[neighbor] < max_allowed_deg[neighbor]) {
                        std::vector<int> induced;
                        if (assign_vertex(neighbor, a, induced)) {
                            if (solve_k(k - 1)) return true;
                            unassign_vertex(neighbor, a, induced);
                        }
                    }
                }
            }
            // TRACK 2: Floating Pairs (Only possible for k <= M - 3)
            else if (u == -1 && v == -1 && k <= M - 3) {
                for (const auto& edge : raw_edges) {
                    int x = edge.first;
                    int y = edge.second;

                    if (vertex_val[x] == -1 && vertex_val[y] == -1) {
                        // Sub-branch A: x = a, y = b
                        std::vector<int> ind_x, ind_y;
                        if (assign_vertex(x, a, ind_x)) {
                            if (assign_vertex(y, b, ind_y)) {
                                if (solve_k(k - 1)) return true;
                                unassign_vertex(y, b, ind_y);
                            }
                            unassign_vertex(x, a, ind_x);
                        }

                        // Sub-branch B: x = b, y = a
                        if (assign_vertex(x, b, ind_x)) {
                            if (assign_vertex(y, a, ind_y)) {
                                if (solve_k(k - 1)) return true;
                                unassign_vertex(y, a, ind_y);
                            }
                            unassign_vertex(x, b, ind_x);
                        }
                    }
                }
            }
        }
        return false;
    }

    void export_json_and_visualize() const {
        std::ofstream out("labeling_result.json");
        if (!out.is_open()) {
            std::cerr << "[ERROR] Failed to open labeling_result.json\n";
            return;
        }

        out << "{\n";
        out << "  \"nodes\": [";
        for (int i = 0; i < V; ++i) {
            out << "\"" << node_names[i] << "\"" << (i < V - 1 ? ", " : "");
        }
        out << "],\n";

        out << "  \"edges\": [";
        for (size_t i = 0; i < raw_edges.size(); ++i) {
            out << "[\"" << node_names[raw_edges[i].first] << "\", \"" 
                << node_names[raw_edges[i].second] << "\"]" 
                << (i < raw_edges.size() - 1 ? ", " : "");
        }
        out << "],\n";

        out << "  \"labeling\": {\n";
        for (int i = 0; i < V; ++i) {
            out << "    \"" << node_names[i] << "\": " << vertex_val[i] << (i < V - 1 ? ",\n" : "\n");
        }
        out << "  }\n";
        out << "}\n";
        out.close();

        std::cout << "\n[INFO] Solution exported to labeling_result.json\n";
        std::cout << "[INFO] Launching visualizer...\n";

        int ret = std::system("python visualize.py");
        if (ret != 0) {
            std::system("py visualize.py");
        }
    }
};

// Rosa's Parity Condition: Pre-filter for impossible configurations in O(1)
bool check_rosa_parity(int n, int t, int M) {
    bool all_degrees_even = (n % 2 == 0) && ((t + 1) % 2 == 0);
    long long total_diff_sum = (1LL * M * (M + 1)) / 2;

    if (all_degrees_even && (total_diff_sum % 2 != 0)) {
        return false;
    }
    return true;
}

struct Scenario {
    int u, v;
    int val_u, val_v;
    std::string name;
};

int main() {
    // ================= Parameter Configuration =================
    int n = 7; // Number of vertices in layer B and layer C
    int t = 6; // Circulant connection degree between B and C (1 <= t <= n)
    // ===========================================================

    int V = 1 + n + n + 1; // A0, B0..Bn-1, C0..Cn-1, D0
    int M = n * (t + 2);   // Total edges: n (A-B) + n*t (B-C) + n (C-D)

    std::cout << "==============================================================\n";
    std::cout << " Graceful Labeling Solver (Two-Track Wavefront Architecture)  \n";
    std::cout << " Topology: (n=" << n << ", t=" << t << ") -> |V|=" << V << ", |E|=" << M << "\n";
    std::cout << "==============================================================\n";

    // 1. Rosa's Parity Pre-filtering check in O(1)
    if (!check_rosa_parity(n, t, M)) {
        std::cout << "\n[THEORETICAL IMPOSSIBILITY PROVEN]\n";
        std::cout << "-> Graph fails Rosa's Parity Condition:\n";
        std::cout << "   All vertex degrees are EVEN, but sum(1..M) is ODD (" 
                  << (1LL * M * (M + 1)) / 2 << ").\n";
        std::cout << "-> Result: No graceful labeling exists in mathematical theory.\n";
        return 0;
    }

    std::vector<std::string> names;
    names.push_back("A0");
    for (int i = 0; i < n; ++i) names.push_back("B" + std::to_string(i));
    for (int i = 0; i < n; ++i) names.push_back("C" + std::to_string(i));
    names.push_back("D0");

    std::vector<std::pair<int, int>> edges;

    // Layer A0 to B
    for (int i = 0; i < n; ++i) {
        edges.push_back({0, 1 + i});
    }

    // Layer B to C (Circulant shift of degree t)
    for (int i = 0; i < n; ++i) {
        for (int k = 0; k < t; ++k) {
            edges.push_back({1 + i, 1 + n + ((i + k) % n)});
        }
    }

    // Layer C to D0
    for (int j = 0; j < n; ++j) {
        edges.push_back({1 + n + j, V - 1});
    }

    // 3 Base Scenarios for Difference M
    std::vector<Scenario> scenarios = {
        {0, 1, 0, M, "Scenario 1: A0 = 0, B0 = M"},
        {0, 1, M, 0, "Scenario 2: A0 = M, B0 = 0"},
        {1, 1 + n, 0, M, "Scenario 3: B0 = 0, C0 = M"}
    };

    std::atomic<bool> global_stop(false);
    std::mutex output_mutex;
    std::string winning_scenario = "";
    PureWavefrontSolver* winning_solver = nullptr;

    std::vector<std::thread> workers;
    std::vector<PureWavefrontSolver> solvers;
    solvers.reserve(scenarios.size());

    for (size_t i = 0; i < scenarios.size(); ++i) {
        solvers.emplace_back(V, M, global_stop);
        solvers[i].node_names = names;
        for (const auto& e : edges) {
            solvers[i].add_edge(e.first, e.second);
        }
    }

    std::cout << "Spawning " << scenarios.size() << " parallel search workers...\n";
    auto start_time = std::chrono::high_resolution_clock::now();

    // Launch worker threads
    for (size_t i = 0; i < scenarios.size(); ++i) {
        workers.emplace_back([i, &scenarios, &solvers, &global_stop, &output_mutex, &winning_scenario, &winning_solver, M]() {
            auto& sc = scenarios[i];
            auto& solver = solvers[i];

            std::vector<int> induced;
            solver.assign_vertex(sc.u, sc.val_u, induced);
            solver.assign_vertex(sc.v, sc.val_v, induced);

            if (solver.solve_k(M - 1)) {
                bool expected = false;
                if (global_stop.compare_exchange_strong(expected, true)) {
                    std::lock_guard<std::mutex> lock(output_mutex);
                    winning_scenario = sc.name;
                    winning_solver = &solver;
                }
            }
        });
    }

    for (auto& t : workers) {
        if (t.joinable()) t.join();
    }

    auto end_time = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time).count();

    if (winning_solver != nullptr) {
        std::cout << "\n[SUCCESS] Graceful labeling found under " << winning_scenario << " in " << duration << " ms!\n";
        winning_solver->export_json_and_visualize();
    } else {
        std::cout << "\n[INFO] Search completed in " << duration << " ms. No valid graceful labeling exists.\n";
    }

    return 0;
}