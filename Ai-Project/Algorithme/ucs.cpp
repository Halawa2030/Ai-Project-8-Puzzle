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