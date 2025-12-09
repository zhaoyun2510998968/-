#include <iostream>
#include <cstring>
#include <algorithm>
#include <climits>
using namespace std;

const int MAXN = 200;  // 小数据上限
bool adj[MAXN][MAXN];
int N, E, C_dummy;

int degree_[MAXN];
int color[MAXN], best_color[MAXN];
int best_k = INT_MAX;

// DSatur 需要的辅助
bool used_color[MAXN];
bool colored[MAXN];

// =============================
// 获取饱和度：邻居中颜色不同的数量
// =============================
int saturation(int u) {
    memset(used_color, false, sizeof(used_color));
    int sat = 0;
    for (int v = 0; v < N; v++) {
        if (adj[u][v] && colored[v]) {
            int c = color[v];
            if (!used_color[c]) {
                used_color[c] = true;
                sat++;
            }
        }
    }
    return sat;
}

// =============================
// 选择下一个节点：DSatur策略
// 1. 最高饱和度
// 2. 若相同，选择度数大的
// =============================
int select_node() {
    int best = -1;
    int best_sat = -1;
    int best_deg = -1;

    for (int i = 0; i < N; i++) {
        if (!colored[i]) {
            int sat = saturation(i);
            if (sat > best_sat ||
                (sat == best_sat && degree_[i] > best_deg)) {
                best = i;
                best_sat = sat;
                best_deg = degree_[i];
            }
        }
    }
    return best;
}

// =============================
// 主递归：尝试给每个点上色
// =============================
void dfs(int used_nodes, int current_k) {

    // 剪枝：当前颜色数 ≥ 最优解
    if (current_k >= best_k) return;

    // 全部染色 → 更新最优解
    if (used_nodes == N) {
        best_k = current_k;
        for (int i = 0; i < N; i++) best_color[i] = color[i];
        return;
    }

    // DSatur 选择点
    int u = select_node();

    // 标记相邻点已经使用的颜色
    bool forbid[MAXN] = {false};
    for (int v = 0; v < N; v++) {
        if (adj[u][v] && colored[v]) {
            forbid[color[v]] = true;
        }
    }

    // 尝试已有颜色 0..current_k-1
    for (int c = 0; c < current_k; c++) {
        if (!forbid[c]) {
            color[u] = c;
            colored[u] = true;

            dfs(used_nodes + 1, current_k);

            colored[u] = false;
        }
    }

    // 尝试新颜色 current_k
    color[u] = current_k;
    colored[u] = true;

    dfs(used_nodes + 1, current_k + 1);

    colored[u] = false;
}

// =============================
// 主程序
// =============================
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("data/GCP/1.txt", "r", stdin);
    freopen("tmp.txt", "w", stdout);
    cin >> N >> E >> C_dummy;
    cout<<N<<" "<<E<<" "<<C_dummy<<endl;
    memset(adj, false, sizeof(adj));
    memset(degree_, 0, sizeof(degree_));

    for (int i = 0; i < E; i++) {
        int u, v;
        cin >> u >> v;
        cout<<u<<" "<<v<<endl;
        adj[u][v] = adj[v][u] = true;
        degree_[u]++, degree_[v]++;
    }

    memset(colored, false, sizeof(colored));

    // 固定一个度数最大的点作为颜色0（对称性破除）
    int start = 0;
    for (int i = 1; i < N; i++)
        if (degree_[i] > degree_[start])
            start = i;

    color[start] = 0;
    colored[start] = true;

    dfs(1, 1);  // 1 个已染色点，当前用了 1 种颜色

    // 输出
    int maxc = 0;
    for (int i = 0; i < N; i++) {
        cout << best_color[i] << "\n";
        maxc = max(maxc, best_color[i]);
    }
//    cout << "颜色数量: " << (maxc + 1) << "\n";
    cerr << "Final Colors: " << maxc+1 << endl;
    return 0;
}
