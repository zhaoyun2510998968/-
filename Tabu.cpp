// Cleaned Tabu.cpp: reads graph as "N E C" then E lines of "u v" and runs one Tabu solve
#include <iostream>
#include <ctime>
#include <string>
#include <fstream>
#include <cstdlib>
#include <vector>
#include <algorithm>

using namespace std;

int N, K;
int* sol; //保存每个点的颜色
int* best_sol; // 保存最优解
int** adj_color_table; //邻域颜色表
int** tabutenure;
int f = 0, best_f = 0; // 冲突数
int **NbID; // 邻接列表压缩
int* num_adj; // 每个顶点的邻居数
int** equ_delt; // 候选移动
bool** Adj;

void Initialize(const string &fileName) {
	ifstream ifs(fileName);
	if (!ifs) {
		cerr << "Cannot open input file: " << fileName << "\n";
		exit(1);
	}

	int E; int dummyC = 0;
	if (!(ifs >> N >> E >> dummyC)) {
		cerr << "Invalid input format in " << fileName << ", expected: N E C\n";
		exit(1);
	}
	if (dummyC > 0) K = dummyC;
	if (K <= 0) K = 49;

	Adj = new bool*[N];
	for (int i = 0; i < N; ++i) {
		Adj[i] = new bool[N];
		for (int j = 0; j < N; ++j) Adj[i][j] = false;
	}

	for (int i = 0; i < E; ++i) {
		int u, v;
		ifs >> u >> v;
		if (!ifs) break;
		if (u>=1 && v>=1 && u<=N && v<=N) {
			Adj[u-1][v-1] = Adj[v-1][u-1] = true;
		}
	}
	ifs.close();

	equ_delt = new int*[N*(K-1)];
	for (int i = 0; i < N*(K-1); ++i) equ_delt[i] = new int[2];

	sol = new int[N];
	srand((unsigned)time(NULL));
	for (int i = 0; i < N; ++i) sol[i] = rand() % K;

	// allocate best_sol and copy initial solution
	best_sol = new int[N];
	for (int i = 0; i < N; ++i) best_sol[i] = sol[i];

	adj_color_table = new int*[N];
	for (int i = 0; i < N; ++i) {
		adj_color_table[i] = new int[K];
		for (int j = 0; j < K; ++j) adj_color_table[i][j] = 0;
	}

	f = 0;
	for (int i = 0; i < N; ++i) {
		for (int j = i+1; j < N; ++j) {
			if (Adj[i][j]) {
				adj_color_table[i][sol[j]]++;
				adj_color_table[j][sol[i]]++;
				if (sol[i] == sol[j]) ++f;
			}
		}
	}
	best_f = f;

	tabutenure = new int*[N];
	for (int i = 0; i < N; ++i) {
		tabutenure[i] = new int[K];
		for (int j = 0; j < K; ++j) tabutenure[i][j] = 0;
	}

	num_adj = new int[N];
	for (int i = 0; i < N; ++i) num_adj[i] = 0;
	NbID = new int*[N];
	for (int i = 0; i < N; ++i) NbID[i] = new int[max(1, N-1)];
	for (int i = 0; i < N; ++i) for (int j = 0; j < max(1, N-1); ++j) NbID[i][j] = 0;

	for (int i = 0; i < N; ++i) {
		for (int j = 0; j < N; ++j) {
			if (Adj[i][j]) {
				int t = num_adj[i]++;
				NbID[i][t] = j;
			}
		}
	}

	for (int i = 0; i < N; ++i) { delete[] Adj[i]; }
	delete[] Adj;
}

int delt; int equ_count=0; int iter; int sel_vertex, sel_color;

void findmove() {
	delt = 1000000000; equ_count = 0;
	for (int i = 0; i < N; ++i) {
		int oldc = sol[i];
		int oldconf = adj_color_table[i][oldc];
		if (oldconf > 0) {
			for (int c = 0; c < K; ++c) if (c != oldc) {
				int delta = adj_color_table[i][c] - oldconf;
				if (delta <= delt && (iter > tabutenure[i][c] || (delta + f) < best_f)) {
					if (delta < delt) { delt = delta; equ_count = 0; }
					equ_delt[equ_count][0] = i; equ_delt[equ_count][1] = c; equ_count++;
				}
			}
		}
	}
	if (equ_count == 0) {
		for (int i = 0; i < N && equ_count < N*(K-1); ++i) for (int c = 0; c < K && equ_count < N*(K-1); ++c) if (c != sol[i]) {
			equ_delt[equ_count][0] = i; equ_delt[equ_count][1] = c; equ_count++;
		}
	}
	int idx = rand() % equ_count;
	sel_vertex = equ_delt[idx][0]; sel_color = equ_delt[idx][1];
}

void makemove() {
	f = delt + f;
	if (f < best_f) {
		best_f = f;
		// save current solution as best
		for (int i = 0; i < N; ++i) best_sol[i] = sol[i];
	}
	int oldc = sol[sel_vertex]; sol[sel_vertex] = sel_color;
	tabutenure[sel_vertex][oldc] = iter + f + (int)(0.6*(rand()%10));
	int cnt = num_adj[sel_vertex];
	for (int i = 0; i < cnt; ++i) {
		int v = NbID[sel_vertex][i];
		adj_color_table[v][oldc]--;
		adj_color_table[v][sel_color]++;
	}
}

int main(int argc, char* argv[]) {
	string input_file = "data/GCP/in/6.txt";
	if (argc > 1) input_file = argv[1];
	if (argc > 2) { int karg = atoi(argv[2]); if (karg>0) K = karg; }
	Initialize(input_file);
	iter = 0; clock_t st = clock();
	while (f) { findmove(); makemove(); iter++; }
	clock_t ed = clock();
	cout << "iter=" << iter << "\t time=" << (ed - st) << endl;

	// 输出最优解大小和最优解
	int maxc = 0;
	for (int i = 0; i < N; ++i) if (best_sol[i] > maxc) maxc = best_sol[i];
	int best_color_count = maxc + 1;
	cout << "Best color count: " << best_color_count << "\n";
	// 输出每个顶点的颜色（0-based）
	for (int i = 0; i < N; ++i) {
		if (i) cout << ' ';
		cout << best_sol[i];
	}
	cout << '\n';

	for (int i = 0; i < N; ++i) delete[] adj_color_table[i]; delete[] adj_color_table;
	delete[] sol;
	delete[] best_sol;
	for (int i = 0; i < N; ++i) delete[] tabutenure[i]; delete[] tabutenure;
	for (int i = 0; i < N; ++i) delete[] NbID[i]; delete[] NbID;
	delete[] num_adj;
	for (int i = 0; i < N*(K-1); ++i) delete[] equ_delt[i]; delete[] equ_delt;
	return 0;
}