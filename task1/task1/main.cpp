#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

vector<vector<int>> adj;
vector<bool> visited;
vector<int> order;

void dfs(int v) {
    visited[v] = true;
    order.push_back(v + 1); // переводим в 1-индексацию для вывода
    for (int to = 0; to < adj.size(); ++to) {
        if (adj[v][to] == 1 && !visited[to]) {
            dfs(to);
        }
    }
}

int main() {
    ifstream in("input.txt");
    if (!in.is_open()) {
        cerr << "Не удалось открыть файл input.txt" << endl;
        return 1;
    }

    int n;
    in >> n;
    adj.resize(n, vector<int>(n));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            in >> adj[i][j];
        }
    }
    in.close();

    visited.assign(n, false);
    dfs(0); // начинаем с вершины 1 (индекс 0)

    cout << "Порядок обхода вершин:";
    for (int v : order) {
        cout << " " << v;
    }
    cout << endl;

    return 0;
}