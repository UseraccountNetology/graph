#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

bool dfs(int v, int parent, const vector<vector<int>>& adj, vector<bool>& visited) {
    visited[v] = true;
    for (int to = 0; to < adj.size(); ++to) {
        if (adj[v][to] == 1) {
            if (!visited[to]) {
                if (dfs(to, v, adj, visited))
                    return true;
            } else if (to != parent) {
                // Нашли обратное ребро к уже посещённой вершине, не являющейся родителем
                return true;
            }
        }
    }
    return false;
}

int main() {
    ifstream in("input.txt");
    if (!in.is_open()) {
        cerr << "Не удалось открыть файл input.txt" << endl;
        return 1;
    }

    int n;
    in >> n;
    vector<vector<int>> adj(n, vector<int>(n));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            in >> adj[i][j];
        }
    }
    in.close();

    vector<bool> visited(n, false);
    bool hasCycle = false;

    for (int i = 0; i < n; ++i) {
        if (!visited[i]) {
            if (dfs(i, -1, adj, visited)) {
                hasCycle = true;
                break;
            }
        }
    }

    if (hasCycle) {
        cout << "В графе есть цикл!" << endl;
    } else {
        cout << "В графе нет циклов" << endl;
    }

    return 0;
}