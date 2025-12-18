
//Iterative Deepening Search :

bool IDS(State start, int maxDepth) {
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
}