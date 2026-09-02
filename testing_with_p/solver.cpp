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
    std::vector<std::string> node_names;
    std::vector<std::vector<int>> adj;
    std::vector<std::vector<bool>> adj_matrix;

    // State tracking per thread
    std::vector<int> vertex_val;
    std::vector<int> val_to_vertex;
    std::vector<bool> diff_covered;
    std::vector<int> current_degree;
    std::vector<int> max_allowed_deg;

    // Reference to global cancellation flag
    std::atomic<bool>& global_stop;

    PureWavefrontSolver(int v_count, int e_count, std::atomic<bool>& stop_flag)
        : V(v_count), M(e_count),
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
        max_allowed_deg[u]++;
        max_allowed_deg[v]++;
    }

    bool assign_vertex(int u, int val, std::vector<int>& induced_diffs) {
        if (vertex_val[u] != -1 || val_to_vertex[val] != -1) return false;

        for (int neighbor : adj[u]) {
            if (vertex_val[neighbor] != -1) {
                int d = std::abs(val - vertex_val[neighbor]);
                if (d == 0 || d > M || diff_covered[d]) {
                    return false;
                }
            }
        }

        vertex_val[u] = val;
        val_to_vertex[val] = u;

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
    }

    // Descending search with atomic early-exit check
    bool solve_k(int k) {
        // Fast cancellation check if another thread has solved the problem
        if (global_stop.load(std::memory_order_relaxed)) {
            return false;
        }

        if (k == 0) return true;

        if (diff_covered[k]) {
            return solve_k(k - 1);
        }

        for (int a = 0; a <= M - k; ++a) {
            int b = a + k;
            int u = val_to_vertex[a];
            int v = val_to_vertex[b];

            // Case 1: Both assigned
            if (u != -1 && v != -1) {
                if (adj_matrix[u][v] && !diff_covered[k]) {
                    diff_covered[k] = true;
                    current_degree[u]++;
                    current_degree[v]++;

                    if (solve_k(k - 1)) return true;

                    current_degree[u]--;
                    current_degree[v]--;
                    diff_covered[k] = false;
                }
            }
            // Case 2: 'a' assigned, branch on 'b'
            else if (u != -1 && v == -1) {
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
            // Case 3: 'b' assigned, branch on 'a'
            else if (u == -1 && v != -1) {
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
        }
        return false;
    }

    void export_json_and_visualize(const std::vector<std::pair<int, int>>& raw_edges) const {
        std::ofstream out("labeling_result.json");
        if (!out.is_open()) {
            std::cerr << "[ERROR] Failed to open labeling_result.json for writing.\n";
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

        std::cout << "\n[INFO] Result saved to labeling_result.json\n";
        std::cout << "[INFO] Launching visualize.py...\n";

        int ret = std::system("python visualize.py");
        if (ret != 0) {
            std::system("py visualize.py");
        }
    }
};

struct Scenario {
    int u, v;
    int val_u, val_v;
    std::string name;
};

int main() {
    // ================= Config =================
    int n = 8;
    int t = 7;
    // ==========================================

    int V = 1 + n + n + 1;
    int M = n * (t + 2);

    std::vector<std::string> names;
    names.push_back("A0");
    for (int i = 0; i < n; ++i) names.push_back("B" + std::to_string(i));
    for (int i = 0; i < n; ++i) names.push_back("C" + std::to_string(i));
    names.push_back("D0");

    std::vector<std::pair<int, int>> edges;
    for (int i = 0; i < n; ++i) edges.push_back({0, 1 + i});
    for (int i = 0; i < n; ++i) {
        for (int k = 0; k < t; ++k) {
            edges.push_back({1 + i, 1 + n + ((i + k) % n)});
        }
    }
    for (int j = 0; j < n; ++j) edges.push_back({1 + n + j, V - 1});

    std::vector<Scenario> scenarios = {
        {0, 1, 0, M, "Scenario 1: A0 = 0, B0 = M"},
        {0, 1, M, 0, "Scenario 2: A0 = M, B0 = 0"},
        {1, 1 + n, 0, M, "Scenario 3: B0 = 0, C0 = M"}
    };

    std::cout << "Starting Multi-Threaded Graceful Solver for (n=" << n << ", t=" << t 
              << ") -> |V|=" << V << ", |E|=" << M << "\n";
    std::cout << "Spawning " << scenarios.size() << " concurrent worker threads...\n";

    std::atomic<bool> global_stop(false);
    std::mutex output_mutex;
    std::string winning_scenario = "";
    PureWavefrontSolver* winning_solver = nullptr;

    auto start_time = std::chrono::high_resolution_clock::now();

    std::vector<std::thread> workers;
    std::vector<PureWavefrontSolver> solvers;
    solvers.reserve(scenarios.size());

    for (size_t i = 0; i < scenarios.size(); ++i) {
        solvers.emplace_back(V, M, global_stop);
        solvers[i].node_names = names;
        for (const auto& e : edges) solvers[i].add_edge(e.first, e.second);
    }

    // Launch worker threads
    for (size_t i = 0; i < scenarios.size(); ++i) {
        workers.emplace_back([i, &scenarios, &solvers, &edges, &global_stop, &output_mutex, &winning_scenario, &winning_solver, M]() {
            auto& sc = scenarios[i];
            auto& solver = solvers[i];

            std::vector<int> induced;
            solver.assign_vertex(sc.u, sc.val_u, induced);
            solver.assign_vertex(sc.v, sc.val_v, induced);

            if (solver.solve_k(M - 1)) {
                // First thread to reach here claims the solution
                bool expected = false;
                if (global_stop.compare_exchange_strong(expected, true)) {
                    std::lock_guard<std::mutex> lock(output_mutex);
                    winning_scenario = sc.name;
                    winning_solver = &solver;
                }
            }
        });
    }

    // Wait for all worker threads to exit
    for (auto& t : workers) {
        if (t.joinable()) t.join();
    }

    auto end_time = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time).count();

    if (winning_solver != nullptr) {
        std::cout << "\n[SUCCESS] Solution discovered by " << winning_scenario << " in " << duration << " ms!\n";
        winning_solver->export_json_and_visualize(edges);
    } else {
        std::cout << "\n[INFO] Search completed. No valid graceful labeling exists.\n";
    }

    return 0;
}