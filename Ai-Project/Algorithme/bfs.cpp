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
