#include <iostream>
#include <fstream>
#include <vector>
#include <queue>

using namespace std;

int main() {
    // Чтение графа из файла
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

    // Запрос начальной вершины у пользователя
    cout << "В графе " << n << " вершин. Введите номер вершины, с которой начнётся обход: ";
    int start;
    cin >> start;

    // Проверка корректности ввода
    if (start < 1 || start > n) {
        cerr << "Ошибка: номер вершины должен быть от 1 до " << n << endl;
        return 1;
    }
    start--; // переводим в 0-индексацию

    // BFS
    vector<bool> visited(n, false);
    queue<int> q;
    vector<int> order;

    q.push(start);
    visited[start] = true;

    while (!q.empty()) {
        int v = q.front();
        q.pop();
        order.push_back(v + 1); // сохраняем в 1-индексации

        for (int to = 0; to < n; ++to) {
            if (adj[v][to] == 1 && !visited[to]) {
                visited[to] = true;
                q.push(to);
            }
        }
    }

    // Вывод результата
    cout << "Порядок обхода вершин:";
    for (int v : order) {
        cout << " " << v;
    }
    cout << endl;

    return 0;
}