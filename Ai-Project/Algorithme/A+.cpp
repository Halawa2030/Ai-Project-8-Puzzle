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