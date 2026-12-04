#include <bits/stdc++.h>

using namespace std;

#define P push_back
#define I insert
#define X extract
#define L lower_bound
#define U upper_bound
#define C count

template <typename T = long long>
using V  = vector<T>;
using ll = long long;
using ul = unsigned long long;
using ii = array<ll, 2>;

auto ckmn(auto &x, auto y) { return y < x ? x = y, true : false; };
auto ckmx(auto &x, auto y) { return y > x ? x = y, true : false; };
auto lso(integral auto n) { return n & (-n); };
auto pop(integral auto n) { return popcount((ul)n); };

#define W(x, y) ((x & y) == y)
#define N(i, n) " \n"[i == n]
#define Z(x, i) (x >> i & 1)
#define F(i, l, r) for (ll i = l; i < r; i++)
#define G(i, l, r) for (ll i = l; i <= r; i++)
#define H(i, r, l) for (ll i = r; i >= l; i--)
#define A(a) (a).begin(), (a).end()
#define S(a) ll(ssize(a))
#define B(a) (a).begin()
#define E(a) (a).end()
#define T(a) prev(E(a))
#define O(a) sort(A(a)), a.erase(unique(A(a)), E(a))

namespace R  = std::ranges;
namespace Vs = std::views;

constexpr int oo = 0x3f3f3f3f;
constexpr ll OO  = 0x3f3f3f3f3f3f3f3f;

mt19937_64
    gen(chrono::steady_clock::now().time_since_epoch().count());

int tc = 1;

void solve_t() {}

int main() {
  cin.tie(nullptr)->sync_with_stdio(false);

  // cin >> tc; // WARN: comment out (?)

  while (tc--) { solve_t(); }

  return 0;
}
