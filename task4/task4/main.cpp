#include <iostream>
#include <fstream>
#include <vector>
#include <queue>

using namespace std;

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

    vector<int> component(n, -1); // -1 означает, что вершина ещё не посещена
    int compCount = 0;

    for (int i = 0; i < n; ++i) {
        if (component[i] == -1) {
            // Начинаем новую компоненту
            compCount++;
            // BFS для поиска всех вершин этой компоненты
            queue<int> q;
            q.push(i);
            component[i] = compCount;

            while (!q.empty()) {
                int v = q.front();
                q.pop();
                for (int to = 0; to < n; ++to) {
                    if (adj[v][to] == 1 && component[to] == -1) {
                        component[to] = compCount;
                        q.push(to);
                    }
                }
            }
        }
    }

    // Вывод результатов
    cout << "Принадлежность вершин компонентам связности:" << endl;
    for (int i = 0; i < n; ++i) {
        cout << i + 1 << " - " << component[i] << endl;
    }
    cout << "Количество компонентов связности в графе: " << compCount << endl;

    return 0;
}