#include <bits/stdc++.h>
using namespace std;

const int N = 12;

string cities[N] = {
    "Addis Ababa", "Bale", "Hawassa", "Arba Minch",
    "Dessie", "Bahir Dar", "Gondar", "Jimma",
    "Tepi", "Dire Dawa", "Harar", "Jijiga"
};

int graph[N][N] = {};

void addEdge(int u, int v) {
    graph[u][v] = 1;
}

int getIndex(string city) {
    for (int i = 0; i < N; i++) {
        if (cities[i] == city)
            return i;
    }
    return -1;
}

bool BFS(int start, int destination) {
    vector<bool> visited(N, false);
    queue<int> q;

    visited[start] = true;
    q.push(start);

    while (!q.empty()) {
        int current = q.front();
        q.pop();

        if (current == destination)
            return true;

        for (int i = 0; i < N; i++) {
            if (graph[current][i] == 1 && !visited[i]) {
                visited[i] = true;
                q.push(i);
            }
        }
    }

    return false;
}

int main() {
    addEdge(0, 1);
    addEdge(0, 2);
    addEdge(0, 3);
    addEdge(0, 4);
    addEdge(0, 5);
    addEdge(0, 7);
    addEdge(0, 9);
    addEdge(2, 3);
    addEdge(5, 4);
    addEdge(5, 6);
    addEdge(6, 0);
    addEdge(7, 8);
    addEdge(9, 10);
    addEdge(10, 11);
    addEdge(11, 9);
    addEdge(11, 10);

    string source, destination;

    cout << "Enter starting city: ";
    getline(cin, source);

    cout << "Enter destination city: ";
    getline(cin, destination);

    int start = getIndex(source);
    int end = getIndex(destination);

    if (start == -1 || end == -1) {
        cout << "Invalid city name\n";
        return 0;
    }

    if (BFS(start, end))
        cout << "Path exists\n";
    else
        cout << "No path exists\n";

    return 1;
}