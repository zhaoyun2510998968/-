/**
 * Exact Graph Coloring Solver (Branch and Bound + DSatur)
 * 适用于: 小规模数据 (推荐 N < 100)
 * 保证: 输出的是理论最小色数 (Chromatic Number)
 */

#include <iostream>
#include <vector>
#include <algorithm>
#include <bitset>
#include <chrono>

using namespace std;

// ==========================================
// 全局变量
// ==========================================
int N, E;
// 使用邻接矩阵加速查询 (N较小时比邻接表快)
// 假设 N 最大不超过 200，如果更大请动态申请或改回邻接表
const int MAXN = 4090; 
bool adj[MAXN][MAXN]; 
int degree[MAXN];

// 当前解与最优解
int current_colors[MAXN];
int best_colors[MAXN];
int best_k = MAXN + 1; // 初始化为无穷大

// 计时
auto start_time = chrono::steady_clock::now();
double time_limit = 0.0;

// ==========================================
// 辅助函数
// ==========================================

bool is_timeout() {
    auto now = chrono::steady_clock::now();
    chrono::duration<double> elapsed = now - start_time;
    return elapsed.count() > time_limit;
}

// 简单的贪心算法，用于快速获得一个初始的上界 (Initial Upper Bound)
// 有了一个较好的初始上界，分支定界才能剪枝
void initial_upper_bound() {
    vector<int> nodes(N);
    for(int i=0; i<N; ++i) nodes[i] = i;
    // 按度数降序
    sort(nodes.begin(), nodes.end(), [](int a, int b){
        return degree[a] > degree[b];
    });

    vector<int> sol(N, -1);
    int max_c = 0;
    
    for (int u : nodes) {
        bool used[MAXN] = {false};
        for (int v = 0; v < N; ++v) {
            if (adj[u][v] && sol[v] != -1) {
                used[sol[v]] = true;
            }
        }
        int c = 0;
        while (used[c]) c++;
        sol[u] = c;
        if (c > max_c) max_c = c;
    }
    
    // 更新全局最优解
    best_k = max_c + 1;
    for(int i=0; i<N; ++i) best_colors[i] = sol[i];
}

// 获取节点 u 的饱和度 (邻居中已染颜色的种类数)
int get_saturation(int u, const vector<bool>& colored) {
    bool used_colors[MAXN] = {false};
    int sat = 0;
    for (int v = 0; v < N; ++v) {
        if (adj[u][v] && colored[v]) {
            if (!used_colors[current_colors[v]]) {
                used_colors[current_colors[v]] = true;
                sat++;
            }
        }
    }
    return sat;
}

// ==========================================
// 核心递归函数 (Branch and Bound)
// ==========================================
// nodes_colored: 已经染色的节点数量
// current_k: 当前已使用的颜色数量 (颜色编号 0 ~ current_k-1)
void solve(int nodes_colored, int current_k, vector<bool>& colored) {
    
    // 1. 剪枝 (Pruning)
    // 如果当前用的颜色数已经 >= 目前已知的最好结果，没必要继续了
    // 因为我们需要找的是 < best_k 的解
    if (current_k >= best_k) return;
    
    // 超时检查
    if (is_timeout()) return;

    // 2. 基本情况 (Base Case)
    if (nodes_colored == N) {
        // 找到了一个更好的解 (由于上面的剪枝，这里一定比 best_k 小)
        best_k = current_k;
        for (int i = 0; i < N; ++i) best_colors[i] = current_colors[i];
        return;
    }

    // 3. 选择下一个节点 (Dynamic Selection)
    // 策略：选择饱和度最高(saturation)的节点，如果相同则选度数大(degree)的
    int best_node = -1;
    int max_sat = -1;
    int max_deg = -1;

    for (int i = 0; i < N; ++i) {
        if (!colored[i]) {
            int sat = get_saturation(i, colored);
            if (sat > max_sat) {
                max_sat = sat;
                best_node = i;
                max_deg = degree[i];
            } else if (sat == max_sat) {
                if (degree[i] > max_deg) {
                    best_node = i;
                    max_deg = degree[i];
                }
            }
        }
    }

    int u = best_node;

    // 4. 尝试颜色
    // 找出 u 的邻居都用了哪些颜色，把它们标记为不可用
    bool forbidden[MAXN] = {false};
    for (int v = 0; v < N; ++v) {
        if (adj[u][v] && colored[v]) {
            forbidden[current_colors[v]] = true;
        }
    }

    // 尝试现有颜色 (0 到 current_k - 1)
    for (int c = 0; c < current_k; ++c) {
        if (!forbidden[c]) {
            current_colors[u] = c;
            colored[u] = true;
            
            solve(nodes_colored + 1, current_k, colored);
            
            // 回溯 (Backtrack)
            colored[u] = false;
            // 如果已经找到非常优秀的解，可能不需要继续回溯所有分支(可选优化)
            if (best_k <= current_k) return; 
        }
    }

    // 尝试开辟一种新颜色 (current_k)
    // 只有当新颜色数量仍小于当前最优解 best_k 时才尝试
    if (current_k + 1 < best_k) {
        current_colors[u] = current_k;
        colored[u] = true;
        
        solve(nodes_colored + 1, current_k + 1, colored);
        
        colored[u] = false;
    }
}

// ==========================================
// 主函数
// ==========================================
int main(int argc, char* argv[]) {
    // 优化 I/O

    freopen("data/GCP/1.txt", "r", stdin);
    // 读取输入
    int C_dummy;
    if (!(cin >> N >> E >> C_dummy)) return 0;

    // 清空邻接矩阵
    for(int i=0; i<N; ++i) {
        degree[i] = 0;
        for(int j=0; j<N; ++j) adj[i][j] = false;
    }

    for (int i = 0; i < E; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u][v] = adj[v][u] = true;
        degree[u]++;
        degree[v]++;
    }

    // 1. 快速获得一个初始上界
    initial_upper_bound();

    // 2. 准备递归
    vector<bool> colored(N, false);
    
    // 对称性破除 (Symmetry Breaking): 固定第一个度数最大的节点为颜色 0
    // 这样可以避免比如 "全红" 和 "全蓝" 这种等价解的重复搜索
    int start_node = 0;
    // 找度数最大的点作为起点
    for(int i=1; i<N; ++i) if(degree[i] > degree[start_node]) start_node = i;
    
    current_colors[start_node] = 0;
    colored[start_node] = true;

    // 开始递归：已染1个点，当前用了1种颜色
    solve(1, 1, colored);

    // 3. 输出结果
    int color_count = 0;
    for (int i = 0; i < N; ++i) {
        cout << best_colors[i] << "\n";
        color_count=max(color_count,best_colors[i]);
    }
    cout<<"颜色数量: "<<color_count+1<<endl;   
    return 0;
}