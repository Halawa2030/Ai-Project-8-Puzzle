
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