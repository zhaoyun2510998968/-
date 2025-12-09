#include <iostream>
#include <vector>
#include <algorithm>
#include <ctime>
#include <cstdlib>
#include <chrono>
#include <random>
#include <climits>
#include <cstring>
#include <iomanip>

using namespace std;

auto start_time = chrono::steady_clock::now();
double time_limit = 100.0;

int N, E;
vector<vector<int>> adj;

mt19937 rng;

vector<int> best_coloring;
int best_k = INT_MAX;
long long max_iter = 1e15;
vector<vector<int>> gamma_matrix;
vector<int> current_sol;
vector<vector<int>> tabu_tensor;
long long iter = 0;

bool is_timeout() {
    auto now = chrono::steady_clock::now();
    chrono::duration<double> elapsed = now - start_time;
    return elapsed.count() > (time_limit - 0.1);
}

int check_validity(const vector<int>& sol) {
    int conflicts = 0;
    int max_c = 0;
    for (int u = 0; u < N; ++u) {
        max_c = max(max_c, sol[u]);
        for (int v : adj[u]) {
            if (u < v && sol[u] == sol[v]) {
                conflicts++;
            }
        }
    }
    if (conflicts > 0) return -1;
    return max_c + 1;
}

vector<int> greedy_initialization() {
    vector<int> sol(N, -1);
    vector<int> nodes(N);
    for(int i=0; i<N; ++i) nodes[i] = i;
    sort(nodes.begin(), nodes.end(), [](int a, int b) {
        return adj[a].size() > adj[b].size();
    });

    int max_c = 0;
    for (int u : nodes) {
        vector<bool> used(N + 1, false);
        for (int v : adj[u]) {
            if (sol[v] != -1) {
                used[sol[v]] = true;
            }
        }
        int c = 0;
        while (used[c]) c++;
        sol[u] = c;
        if (c > max_c) max_c = c;
    }
    return sol;
}

void init_tabu(int k) {
    uniform_int_distribution<int> dist(0, k - 1);
    for (int i = 0; i < N; ++i) {
        current_sol[i] = dist(rng);
    }

    for (int i = 0; i < N; ++i) {
        fill(gamma_matrix[i].begin(), gamma_matrix[i].end(), 0);
    }

    for (int u = 0; u < N; ++u) {
        for (int v : adj[u]) {
            gamma_matrix[u][current_sol[v]]++;
        }
    }

    for(int i=0; i<N; ++i) {
        fill(tabu_tensor[i].begin(), tabu_tensor[i].end(), 0);
    }
    iter = 0;
}

bool solve_tabu(int k) {
    init_tabu(k);

    int current_conflicts = 0;
    for (int u = 0; u < N; ++u) {
        current_conflicts += gamma_matrix[u][current_sol[u]];
    }
    current_conflicts /= 2;

    if (current_conflicts == 0) return true;

    max_iter *= N;
    vector<int> conflicting_nodes;

    while (iter < max_iter) {
        if (is_timeout()) return false;
        iter++;

        conflicting_nodes.clear();
        for (int u = 0; u < N; ++u) {
            if (gamma_matrix[u][current_sol[u]] > 0) {
                conflicting_nodes.push_back(u);
            }
        }

        if (conflicting_nodes.empty()) {
            return true;
        }

        int best_node = -1;
        int best_color = -1;
        int best_delta = INT_MIN;

        for (int u : conflicting_nodes) {
            int old_c = current_sol[u];
            int cost_old = gamma_matrix[u][old_c];

            for (int new_c = 0; new_c < k; ++new_c) {
                if (new_c == old_c) continue;

                int cost_new = gamma_matrix[u][new_c];
                int delta = cost_old - cost_new;

                bool is_tabu = (tabu_tensor[u][new_c] > iter);
                bool aspiration = (current_conflicts - delta < 0);

                if (!is_tabu || aspiration) {
                    if (delta > best_delta) {
                        best_delta = delta;
                        best_node = u;
                        best_color = new_c;
                    } else if (delta == best_delta) {
                        if (rng() % 2 == 0) {
                            best_node = u;
                            best_color = new_c;
                        }
                    }
                }
            }
        }

        if (best_node != -1) {
            int u = best_node;
            int old_c = current_sol[u];
            int new_c = best_color;

            current_sol[u] = new_c;
            current_conflicts -= best_delta;

            for (int v : adj[u]) {
                gamma_matrix[v][old_c]--;
                gamma_matrix[v][new_c]++;
            }

            int tenure = (int)(0.6 * current_conflicts) + (rng() % 10);
            tabu_tensor[u][old_c] = iter + tenure;

            if (current_conflicts == 0) return true;
        } else {
            continue;
        }
    }

    return false;
}

int main(int argc, char* argv[]) {

    string input_file = "data/GCP/in/9.txt";
    if (argc > 1) {
        input_file = argv[1];
    }
    
    freopen(input_file.c_str(), "r", stdin);
    freopen("tmp.txt", "w", stdout);

    int dummy_C;
    if (!(cin >> N >> E >> dummy_C)) return 0;
    cout<<N<<" "<<E<<" "<<dummy_C<<"\n";
    adj.resize(N);
    for (int i = 0; i < E; ++i) {
        int u, v;
        cin >> u >> v;
        cout<<u<<" "<<v<<"\n";
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    gamma_matrix.resize(N, vector<int>(N + 1, 0)); 
    tabu_tensor.resize(N, vector<int>(N + 1, 0));
    current_sol.resize(N);

    best_coloring = greedy_initialization();
    best_k = 0;
    for(int c : best_coloring) if(c + 1 > best_k) best_k = c + 1;

    int target_k = best_k - 1;

    while (target_k > 0 && !is_timeout()) {
        bool success = solve_tabu(target_k);

        if (success) {
            best_coloring = current_sol;
            best_k = target_k;
            target_k--;
        } else {
            if (is_timeout()) break;
        //    break;
        }
    }

    for (int i = 0; i < N; ++i) {
        cout << best_coloring[i] << "\n";
    }

    cerr << "Nodes: " << N << ", Edges: " << E << endl;
    cerr << "Final Colors: " << best_k << endl;
    cerr << "Time Elapsed: " << (chrono::duration<double>(chrono::steady_clock::now() - start_time)).count() << "s" << endl;

    return 0;
}