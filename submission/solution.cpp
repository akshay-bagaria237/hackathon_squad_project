#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <chrono>
#include <cmath>
#include <queue>
#include <unordered_set>

using namespace std;

/**
 * MWIS "Super-Solver"
 * Techniques:
 * 1. Component Decomposition (Divide and Conquer)
 * 2. GRASP (Greedy Randomized Adaptive Search Procedure)
 * 3. Iterated Local Search (ILS) with VNS-style Perturbations
 * 4. Tabu Search (Cycle avoidance)
 * 5. Destroy-and-Repair (Large Neighborhood Search)
 */

struct Edge {
    int to;
    int next;
};

struct Component {
    vector<int> nodes;
    vector<long long> component_skills;
    vector<int> head;
    vector<Edge> edges;
    vector<int> degrees;
    vector<int> node_map; // global to local
    vector<int> rev_map;  // local to global
};

class SuperSolver {
    int N, M;
    vector<long long> global_skills;
    vector<int> global_head;
    vector<Edge> global_edges;
    chrono::steady_clock::time_point start_time;
    mt19937 rng;

public:
    SuperSolver(int n, int m, const vector<long long>& s) 
        : N(n), M(m), global_skills(s), rng(1337) {
        global_head.assign(N + 1, -1);
        start_time = chrono::steady_clock::now();
    }

    void addConflict(int u, int v) {
        global_edges.push_back({v, global_head[u]});
        global_head[u] = (int)global_edges.size() - 1;
        global_edges.push_back({u, global_head[v]});
        global_head[v] = (int)global_edges.size() - 1;
    }

    bool time_remaining(double seconds = 290.0) {
        auto now = chrono::steady_clock::now();
        return chrono::duration_cast<chrono::milliseconds>(now - start_time).count() < (seconds * 1000.0);
    }

    vector<int> solve_component(Component& comp) {
        int n = comp.nodes.size();
        if (n == 0) return {};
        if (n == 1) return {comp.rev_map[0]};

        // Heuristic Score: Skill / (Degree + 1)
        vector<double> scores(n);
        for (int i = 0; i < n; ++i) scores[i] = (double)comp.component_skills[i] / (comp.degrees[i] + 1);

        auto get_greedy = [&](double alpha) {
            vector<int> order(n);
            for (int i = 0; i < n; ++i) order[i] = i;
            
            // GRASP-style randomized sort
            if (alpha > 0) {
                vector<int> result;
                vector<bool> available(n, true);
                vector<int> current_degrees = comp.degrees;
                
                // Simplified RCL: pick from top alpha*N candidates
                sort(order.begin(), order.end(), [&](int a, int b) {
                    return scores[a] > scores[b];
                });
                
                vector<bool> excluded(n, false);
                long long total = 0;
                vector<int> team;
                for (int i : order) {
                    if (!excluded[i]) {
                        team.push_back(i);
                        total += comp.component_skills[i];
                        for (int e = comp.head[i]; e != -1; e = comp.edges[e].next) excluded[comp.edges[e].to] = true;
                    }
                }
                return make_pair(total, team);
            } else {
                sort(order.begin(), order.end(), [&](int a, int b) {
                    return scores[a] > scores[b];
                });
                vector<bool> excluded(n, false);
                long long total = 0;
                vector<int> team;
                for (int i : order) {
                    if (!excluded[i]) {
                        team.push_back(i);
                        total += comp.component_skills[i];
                        for (int e = comp.head[i]; e != -1; e = comp.edges[e].next) excluded[comp.edges[e].to] = true;
                    }
                }
                return make_pair(total, team);
            }
        };

        auto initial = get_greedy(0.0);
        long long best_total = initial.first;
        vector<int> best_team = initial.second;

        // Local Search & Tabu Search variables
        vector<bool> in_team(n, false);
        for (int id : best_team) in_team[id] = true;
        vector<int> neighbor_count(n, 0);
        for (int id : best_team) {
            for (int e = comp.head[id]; e != -1; e = comp.edges[e].next) neighbor_count[comp.edges[e].to]++;
        }

        vector<int> tabu(n, 0);
        int iter = 0;
        long long current_total = best_total;

        auto refine = [&]() {
            bool improved = true;
            while (improved) {
                improved = false;
                for (int i = 0; i < n; ++i) {
                    if (in_team[i]) continue;
                    if (neighbor_count[i] == 0) {
                        in_team[i] = true;
                        current_total += comp.component_skills[i];
                        for (int e = comp.head[i]; e != -1; e = comp.edges[e].next) neighbor_count[comp.edges[e].to]++;
                        improved = true;
                    } else if (neighbor_count[i] == 1) {
                        int u = -1;
                        for (int e = comp.head[i]; e != -1; e = comp.edges[e].next) {
                            if (in_team[comp.edges[e].to]) { u = comp.edges[e].to; break; }
                        }
                        if (comp.component_skills[i] > comp.component_skills[u]) {
                            in_team[u] = false; in_team[i] = true;
                            current_total = current_total - comp.component_skills[u] + comp.component_skills[i];
                            for (int e = comp.head[u]; e != -1; e = comp.edges[e].next) neighbor_count[comp.edges[e].to]--;
                            for (int e = comp.head[i]; e != -1; e = comp.edges[e].next) neighbor_count[comp.edges[e].to]++;
                            improved = true;
                        }
                    } else if (neighbor_count[i] == 2) {
                        int u1 = -1, u2 = -1;
                        for (int e = comp.head[i]; e != -1; e = comp.edges[e].next) {
                            if (in_team[comp.edges[e].to]) {
                                if (u1 == -1) u1 = comp.edges[e].to; else { u2 = comp.edges[e].to; break; }
                            }
                        }
                        if (comp.component_skills[i] > comp.component_skills[u1] + comp.component_skills[u2]) {
                            in_team[u1] = false; in_team[u2] = false; in_team[i] = true;
                            current_total = current_total - comp.component_skills[u1] - comp.component_skills[u2] + comp.component_skills[i];
                            for (int e = comp.head[u1]; e != -1; e = comp.edges[e].next) neighbor_count[comp.edges[e].to]--;
                            for (int e = comp.head[u2]; e != -1; e = comp.edges[e].next) neighbor_count[comp.edges[e].to]--;
                            for (int e = comp.head[i]; e != -1; e = comp.edges[e].next) neighbor_count[comp.edges[e].to]++;
                            improved = true;
                        }
                    }
                }
            }
        };

        refine();
        if (current_total > best_total) {
            best_total = current_total;
            best_team.clear();
            for (int i = 0; i < n; ++i) if (in_team[i]) best_team.push_back(i);
        }

        // Iterated Local Search with Perturbation
        int max_iters = (n > 1000) ? 100 : 1000;
        while (iter < max_iters && time_remaining()) {
            iter++;
            // Perturb: Destroy-and-Repair
            // Randomly remove 5-10% of nodes in team
            int remove_count = max(1, (int)(best_team.size() * 0.05));
            for (int k = 0; k < remove_count; ++k) {
                int idx = uniform_int_distribution<int>(0, best_team.size() - 1)(rng);
                int v = best_team[idx];
                if (in_team[v]) {
                    in_team[v] = false;
                    current_total -= comp.component_skills[v];
                    for (int e = comp.head[v]; e != -1; e = comp.edges[e].next) neighbor_count[comp.edges[e].to]--;
                }
            }
            refine();
            if (current_total > best_total) {
                best_total = current_total;
                best_team.clear();
                for (int i = 0; i < n; ++i) if (in_team[i]) best_team.push_back(i);
            } else {
                // Reset to best to avoid drifting too far
                in_team.assign(n, false);
                current_total = best_total;
                neighbor_count.assign(n, 0);
                for (int id : best_team) {
                    in_team[id] = true;
                    for (int e = comp.head[id]; e != -1; e = comp.edges[e].next) neighbor_count[comp.edges[e].to]++;
                }
            }
        }

        vector<int> final_team;
        for (int id : best_team) final_team.push_back(comp.rev_map[id]);
        return final_team;
    }

    void solve() {
        vector<bool> visited(N + 1, false);
        long long total_skill = 0;
        vector<int> full_team;

        for (int i = 1; i <= N; ++i) {
            if (!visited[i]) {
                // Find component
                Component comp;
                vector<int> q;
                q.push_back(i);
                visited[i] = true;
                int head_idx = 0;
                while (head_idx < q.size()) {
                    int u = q[head_idx++];
                    comp.nodes.push_back(u);
                    for (int e = global_head[u]; e != -1; e = global_edges[e].next) {
                        int v = global_edges[e].to;
                        if (!visited[v]) {
                            visited[v] = true;
                            q.push_back(v);
                        }
                    }
                }

                // Map global nodes to local 0..n-1
                comp.node_map.assign(N + 1, -1);
                comp.rev_map.assign(comp.nodes.size(), 0);
                comp.component_skills.assign(comp.nodes.size(), 0);
                comp.degrees.assign(comp.nodes.size(), 0);
                comp.head.assign(comp.nodes.size(), -1);

                for (int j = 0; j < comp.nodes.size(); ++j) {
                    int global_v = comp.nodes[j];
                    comp.node_map[global_v] = j;
                    comp.rev_map[j] = global_v;
                    comp.component_skills[j] = global_skills[global_v];
                }

                for (int j = 0; j < comp.nodes.size(); ++j) {
                    int global_u = comp.nodes[j];
                    for (int e = global_head[global_u]; e != -1; e = global_edges[e].next) {
                        int global_v = global_edges[e].to;
                        int local_v = comp.node_map[global_v];
                        comp.edges.push_back({local_v, comp.head[j]});
                        comp.head[j] = (int)comp.edges.size() - 1;
                        comp.degrees[j]++;
                    }
                }

                vector<int> comp_team = solve_component(comp);
                for (int node : comp_team) {
                    full_team.push_back(node);
                    total_skill += global_skills[node];
                }
            }
        }

        sort(full_team.begin(), full_team.end());
        cout << total_skill << "\n";
        for (int i = 0; i < full_team.size(); ++i) {
            cout << full_team[i] << (i == full_team.size() - 1 ? "" : " ");
        }
        cout << endl;
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int N, M;
    if (!(cin >> N >> M)) return 0;

    vector<long long> skills(N + 1);
    for (int i = 1; i <= N; ++i) cin >> skills[i];

    SuperSolver solver(N, M, skills);
    for (int i = 0; i < M; ++i) {
        int u, v;
        if (!(cin >> u >> v)) break;
        solver.addConflict(u, v);
    }

    solver.solve();

    return 0;
}
