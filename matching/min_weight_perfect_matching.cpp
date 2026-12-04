#include "../templates/base_template.hpp"

// NOTE: 0-indexed n x m cost matrix `a` with n <= m, O(n^2 m);
// returns
//       {min total cost, col[i] = column assigned to row i}
template <typename T>
pair<T, V<int>> hungarian(const V<V<T>> &a) {
  int n = S(a), m = S(a[0]);
  const T INF = numeric_limits<T>::max();
  V<T> u(n + 1), v(m + 1); // NOTE: internally one-indexed
  V<int> p(m + 1), way(m + 1), col(n);
  F(i, 1, n + 1) {
    p[0] = i;
    int j0 = 0;
    V<T> minv(m + 1, INF);
    V<bool> used(m + 1);
    do {
      used[j0] = true;
      int i0 = p[j0], j1 = 0;
      T delta = INF;
      F(j, 1, m + 1) if (!used[j]) {
        T cur = a[i0 - 1][j - 1] - u[i0] - v[j];
        if (cur < minv[j]) minv[j] = cur, way[j] = j0;
        if (minv[j] < delta) delta = minv[j], j1 = j;
      }
      F(j, 0, m + 1) {
        if (used[j]) u[p[j]] += delta, v[j] -= delta;
        else minv[j] -= delta;
      }
      j0 = j1;
    } while (p[j0]);
    do {
      int j1 = way[j0];
      p[j0] = p[j1], j0 = j1;
    } while (j0);
  }
  F(j, 1, m + 1) if (p[j]) col[p[j] - 1] = j - 1;
  return { -v[0], col };
}
