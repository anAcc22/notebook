#include "../templates/base_template.hpp"

// NOTE: functional graph i -> nxt[i], returns all of its cycles
V<V<int>> find_cycles(const V<int> &nxt) {
  V<int> state(S(nxt)); // NOTE: 0 = unseen, 1 = on path, 2 = done
  V<V<int>> cycles;
  F(i, 0, S(nxt)) {
    V<int> path;
    int u = i;
    while (!state[u]) state[u] = 1, path.P(u), u = nxt[u];
    if (state[u] == 1) cycles.P(V<int>(R::find(path, u), E(path)));
    for (int v : path) state[v] = 2;
  }
  return cycles;
}
