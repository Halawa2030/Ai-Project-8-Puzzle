#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
#include <stack>
#include <unordered_map>
#include <cmath>
#include <string>
#include <sstream>
using namespace std;

typedef long long state_t;
const state_t GOAL = 123456780LL;

// --- Utilities ---

state_t encode(const vector<int>& b) {
    state_t res = 0;
    for (int x : b) res = res * 10 + x;
    return res;
}

vector<int> decode(state_t s) {
    vector<int> b(9);
    for (int i = 8; i >= 0; i--) {
        b[i] = s % 10;
        s /= 10;
    }
    return b;
}

bool isSolvable(vector<int> b) {
    int inv = 0;
    for (int i = 0; i < 9; i++)
        for (int j = i + 1; j < 9; j++)
            if (b[i] && b[j] && b[i] > b[j]) inv++;
    return (inv % 2 == 0);
}

int getH(state_t s) { 
    vector<int> b = decode(s);
    int h = 0;
    for (int i = 0; i < 9; i++) {
        if (b[i] == 0) continue;
        int target = b[i] - 1;
        h += abs(i / 3 - target / 3) + abs(i % 3 - target % 3);
    }
    return h;
}

vector<state_t> getNeighbors(state_t s) {
    vector<state_t> neighbors;
    vector<int> b = decode(s);
    int z = find(b.begin(), b.end(), 0) - b.begin();
    int r = z / 3, c = z % 3;
    int dr[] = { 0, 0, 1, -1 }, dc[] = { 1, -1, 0, 0 };

    for (int i = 0; i < 4; i++) {
        int nr = r + dr[i], nc = c + dc[i];
        if (nr >= 0 && nr < 3 && nc >= 0 && nc < 3) {
            vector<int> next_b = b;
            swap(next_b[z], next_b[nr * 3 + nc]);
            neighbors.push_back(encode(next_b));
        }
    }
    return neighbors;
}

void printPath(unordered_map<state_t, state_t>& parent, state_t curr) {
    vector<state_t> path;
    while (curr != -1) {
        path.push_back(curr);
        curr = (parent.count(curr) ? parent[curr] : -1);
    }
    reverse(path.begin(), path.end());
    cout << "\nSolution Found! Moves: " << path.size() - 1 << "\n";
    for (state_t s : path) {
        vector<int> b = decode(s);
        for (int i = 0; i < 9; i++) {
            cout << (b[i] == 0 ? ". " : to_string(b[i]) + " ");
            if (i % 3 == 2) cout << "\n";
        }
        cout << "---\n";
    }
}

// --- Algorithms ---

void BFS(state_t start) {
    queue<state_t> q;
    unordered_map<state_t, state_t> parent;
    q.push(start);
    parent[start] = -1;

    while (!q.empty()) {
        state_t curr = q.front(); q.pop();
        if (curr == GOAL) { printPath(parent, curr); return; }
        for (state_t nxt : getNeighbors(curr)) {
            if (!parent.count(nxt)) {
                parent[nxt] = curr;
                q.push(nxt);
            }
        }
    }
}

bool DLS(state_t curr, int limit, unordered_map<state_t, state_t>& parent) {
    if (curr == GOAL) return true;
    if (limit <= 0) return false;
    for (state_t nxt : getNeighbors(curr)) {
        if (!parent.count(nxt)) {
            parent[nxt] = curr;
            if (DLS(nxt, limit - 1, parent)) return true;
            parent.erase(nxt); // Backtrack
        }
    }
    return false;
}

void IDS(state_t start, int max_d) {
    for (int d = 0; d <= max_d; d++) {
        unordered_map<state_t, state_t> parent;
        parent[start] = -1;
        if (DLS(start, d, parent)) {
            cout << "Found at depth " << d;
            printPath(parent, GOAL);
            return;
        }
    }
    cout << "No solution within depth limit.\n";
}

void UCS(state_t start) {
    using Node = pair<int, state_t>;
    priority_queue<Node, vector<Node>, greater<Node>> pq;
    unordered_map<state_t, int> dist;
    unordered_map<state_t, state_t> parent;

    pq.push({ 0, start });
    dist[start] = 0;
    parent[start] = -1;

    while (!pq.empty()) {
        state_t curr = pq.top().second; pq.pop();
        if (curr == GOAL) { printPath(parent, curr); return; }
        for (state_t nxt : getNeighbors(curr)) {
            if (!dist.count(nxt) || dist[curr] + 1 < dist[nxt]) {
                dist[nxt] = dist[curr] + 1;
                parent[nxt] = curr;
                pq.push({ dist[nxt], nxt });
            }
        }
    }
}

void AStar(state_t start) {
    using Node = pair<int, state_t>;
    priority_queue<Node, vector<Node>, greater<Node>> pq;
    unordered_map<state_t, int> g;
    unordered_map<state_t, state_t> parent;

    pq.push({ getH(start), start });
    g[start] = 0;
    parent[start] = -1;

    while (!pq.empty()) {
        state_t curr = pq.top().second; pq.pop();
        if (curr == GOAL) { printPath(parent, curr); return; }
        for (state_t nxt : getNeighbors(curr)) {
            int new_g = g[curr] + 1;
            if (!g.count(nxt) || new_g < g[nxt]) {
                g[nxt] = new_g;
                parent[nxt] = curr;
                pq.push({ new_g + getH(nxt), nxt });
            }
        }
    }
}

int main() {
    vector<int> b(9);
    cout << "Enter 9 numbers (0 for blank): ";
    for (int i = 0; i < 9; i++) cin >> b[i];

    if (!isSolvable(b)) {
        cout << "Error: This puzzle is unsolvable.\n";
        return 0;
    }

    state_t start = encode(b);
    cout << "Select: 1:BFS, 2:DFS(DLS), 3:IDS, 4:UCS, 5:A*\n";
    int choice; cin >> choice;

    switch (choice) {
    case 1: BFS(start); break;
    case 2: {
        unordered_map<state_t, state_t> p; p[start] = -1;
        if (DLS(start, 20, p)) printPath(p, GOAL);
        else cout << "Not found in limit 20\n";
        break;
    }
    case 3: IDS(start, 25); break;
    case 4: UCS(start); break;
    case 5: AStar(start); break;
    default: cout << "Invalid choice\n";
    }
    return 0;
}