// NOTE: formatter (prettypst): https://github.com/antonWetzel/prettypst
#set page(paper: "a4", flipped: true, margin: 0.5cm, columns: 3, header: context [
  Nanyang Technological University (_PYN Particles_)
  #h(1fr)
  #counter(page).display("1")
])
#set columns(gutter: 5pt)
#set text(font: "Alegreya", size: 7pt)
#set raw(theme: "themes/Lazy.tmTheme")
#set heading(numbering: "1.")

// NOTE: no ligatures, so the code reads exactly as it is typed
#show raw: set text(font: "Maple Mono", size: 6pt, features: (calt: 0))

#import "@preview/codelst:2.0.2": sourcecode as codelst-sourcecode, sourcefile as codelst-sourcefile

#let sourcefile(section_color, filename, ..args) = codelst-sourcefile(read(filename), file: filename, frame: block.with(
  fill: none,
  stroke: (paint: section_color, thickness: 0.75pt, dash: "densely-dash-dotted"),
  radius: 2pt,
  inset: (x: 5pt, y: 2.5pt),
), gutter: 5pt, numbers-start: 1, ..args)

#let INTRODUCTION_COLOR = color.hsl(0deg, 70%, 40%)
#let DSU_COLOR = color.hsl(50deg, 70%, 40%)
#let SORTING_COLOR = color.hsl(100deg, 70%, 40%)
#let MATCHING_COLOR = color.hsl(150deg, 70%, 40%)
#let SQRT_COLOR = color.hsl(200deg, 70%, 40%)
#let TREAP_COLOR = color.hsl(250deg, 70%, 40%)
#let GRAPH_COLOR = color.hsl(300deg, 70%, 40%)
#let FLOW_COLOR = color.hsl(350deg, 70%, 40%)
#let SPARSE_TABLE_COLOR = color.hsl(400deg, 70%, 40%)
#let FENWICK_COLOR = color.hsl(450deg, 70%, 40%)
#let SEGMENT_TREE_COLOR = color.hsl(500deg, 70%, 40%)
#let CONVOLUTION_COLOR = color.hsl(550deg, 70%, 40%)
#let MATH_COLOR = color.hsl(600deg, 70%, 40%)
#let STRING_COLOR = color.hsl(650deg, 70%, 40%)
#let DP_COLOR = color.hsl(700deg, 70%, 40%)

#let INFI = 1000

= Introduction

Most snippets assume the following macros.

#sourcefile(INTRODUCTION_COLOR, "templates/base_template.cpp", showrange: (1, 35))

== Template Gotchas

- Single capital letters are macros. Never use them as names. `int L = 0;`
  becomes `int lower_bound = 0;`.
- `F`, `G` and `H` loop variables are `ll`, and so is `S(a)`. Mixing them with
  `int` breaks `min`/`max` (e.g., `min(S(a), n)` needs `n` to be `ll`).
- `1 << k` is an `int`. Use `1LL << k` when `k >= 31`.
- `oo` is for `int`, `OO` is for `ll`. `oo + oo` does not overflow.
- `memset(a, 0x3f, sizeof a)` fills an `int` array with `oo` and an `ll` array
  with `OO`. For `std::array`, use `a.data()`.

== Template (Proton)

#sourcefile(INTRODUCTION_COLOR, "templates/proton_template.cpp", showrange: (1, 19))

== Template (Khai)

#sourcefile(INTRODUCTION_COLOR, "templates/khai_template.cpp", showrange: (1, 21))

== Compilation

Put these in `.bashrc`. Use `g` to check the speed. Use `gd` when debugging: it
is slow, but it catches out-of-bounds accesses and undefined behaviour.

```bash
g() { g++ -std=c++23 -O2 -Wall -Wextra -o out "$1" && ./out; }
gd() {
  g++ -std=c++23 -g -Wall -Wextra -D_GLIBCXX_DEBUG \
    -fsanitize=address,undefined -o out "$1" && ./out
}
```

Usage: `g a.cpp < in`.

== Pragmas

Put these above `#include`. They help with `bitset` and simple loops. If you
get a runtime error on the judge, remove `avx2` (the CPU may not support it).

```cpp
#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,popcnt,lzcnt")
```

== I/O

For large inputs, it may be necessary to enable fast I/O.

```cpp
cin.tie(nullptr)->sync_with_stdio(false);
```

Regarding interactive problems, remember to flush the stream using `endl`!

== Bit Tricks

```cpp
for (ll s = m; s; s = (s - 1) & m) {} // NOTE: non-empty submasks
// NOTE: over all m, this is O(3^n) in total
i ^ (i >> 1)        // NOTE: Gray code, neighbours differ by 1 bit
__lg(x)             // NOTE: floor(log2(x)), x > 0
countr_zero(ul(x))  // NOTE: trailing zeros, x != 0
bit_ceil(ul(x))     // NOTE: smallest power of 2 >= x
```

The template also has `pop(x)` (set bits), `lso(x)` (lowest set bit),
`Z(x, i)` (bit `i` of `x`) and `W(x, y)` (`x` contains all bits of `y`).

== Bitset

`bitset<N>` is an array of bits where `&`, `|`, `^`, `<<`, `>>` and `count()`
work on 64 bits at once, so a loop over it is about 64 times faster. Use it to
speed up $O(n^2)$ boolean work: subset sums (`can |= can << x`), reachability
(`reach[u] |= reach[v]`), or common neighbours
(`(adj[u] & adj[v]).count()`). Loop over set bits with `b._Find_first()` and `b._Find_next(i)`
(both return `N` when there are none). Add the `popcnt` pragma.

`N` must be a constant. If the size is only known at runtime (e.g. many bitsets
whose sizes add up to $10^6$), use `Bitset` below. It has the same ops, plus
`a - b` (bits in `a` but not `b`). To loop over the set bits:
```cpp
for (int i = b.next(0); i < b.n; i = b.next(i + 1)) {}
```

#sourcefile(INTRODUCTION_COLOR, "others/bitset.cpp", showrange: (3, INFI))

== Ternary Search

Finds the peak of a function that goes up, then down. Example: `f(x)` is the
profit at price `x`. Each step compares two points and throws away the side
that cannot hold the peak.
- On integers it is a binary search on "is `f` still going up at `mi`", i.e.
  `f(mi) < f(mi + 1)`. `f` must be strictly increasing before the peak. If it
  has flat parts before the peak, the search can get stuck on them.
- On reals, 100 steps shrink the range by $(2/3)^100 approx 10^(-18)$.
- For a minimum (e.g. `f` is convex), use `>` instead of `<`. Sums and maxes of
  convex functions are convex, e.g. $sum |x - a_i|$ or $max_i (m_i x + b_i)$.
- For a 2D convex `f(x, y)`, nest them: ternary search on `x`, where each
  `f(x)` is a ternary search on `y`.

#sourcefile(INTRODUCTION_COLOR, "others/ternary_search.cpp", showrange: (3, INFI))

== Coordinate Compression

Maps values to `0, 1, ..., S(b) - 1` while keeping their order. `b[a[i]]` gives
back the original value.

```cpp
auto b = a;
O(b); // NOTE: sort and remove duplicates
for (ll &x : a) x = R::lower_bound(b, x) - B(b);
```

== Rotation

The second argument is the element that ends up first. Needs `0 <= k <= n`, so
use `k %= n` first.

```cpp
// NOTE: with k = 2
R::rotate(a, B(a) + k); // NOTE: left by k, "abcde" -> "cdeab"
R::rotate(a, E(a) - k); // NOTE: right by k, "abcde" -> "deabc"
```

== Order Statistic Tree

For a multiset, store `ii{ value, unique_id }` instead of using `less_equal`
(which breaks `find`, `erase` and `lower_bound`).

#sourcefile(INTRODUCTION_COLOR, "others/ost.cpp", showrange: (3, INFI))

== Custom Hash

While this slows down `unordered_map` a little, it helps prevent hacks.

#sourcefile(INTRODUCTION_COLOR, "others/custom_hash.cpp", showrange: (3, INFI))

== Random Number Generation

`gen` is already declared in the template. To produce a random integer in the
closed interval $[l, r]$, use `uniform_int_distribution<ll>(l, r)(gen)`. To shuffle,
use `R::shuffle(a, gen)`.

== Python

```python
import sys
from math import isqrt, gcd, lcm, comb
from fractions import Fraction
from decimal import Decimal, getcontext
input = sys.stdin.readline  # NOTE: fast, but keeps the '\n'
sys.setrecursionlimit(1 << 25)
sys.set_int_max_str_digits(0)  # NOTE: int(s) on long strings
getcontext().prec = 100  # NOTE: significant digits of Decimal
isqrt(n)  # NOTE: exact floor(sqrt(n)), works for huge n
Fraction(1, 3) + Fraction(1, 6)  # NOTE: exact, gives 1/2
pow(a, -1, m)  # NOTE: modular inverse
print(f"{Decimal(2).sqrt():.6f}")
```

Deep recursion can still crash. If so, run `main` with a bigger stack.

```python
import threading
threading.stack_size(1 << 27)
threading.Thread(target=main).start()
```

= Disjoint Set Union

`parent[x]` is negative iff `x` is a root, in which case `-parent[x]` is the size
of its set. `comps` and `largest` track the number of components and the size of
the largest one; omit them if not needed. Works for both zero- and one-indexed
nodes (with one-indexing, the unused node `0` counts towards `comps`).

#sourcefile(DSU_COLOR, "dsu/dsu.cpp", showrange: (3, INFI))

== Rollback Variant

Undo the latest unites. Save `t = snapshot()`, do some unites, then call
`rollback(t)` to go back. Failed unites are not recorded, so you do not need to
count them. Typical uses: divide and conquer over queries, and checking if a set
of edges can all be in some MST.

#sourcefile(DSU_COLOR, "dsu/rollback_dsu.cpp", showrange: (3, INFI))

=== Offline Dynamic Connectivity

Edges are added and removed over time, and we answer queries in between. Read
all operations first. Operation `t` is time `t`. An edge exists from the time it
is added until the time before it is removed. Each such interval goes onto
$O(log q)$ nodes of a segment tree over time. A DFS on that tree unites a node's
edges on the way down and rolls them back on the way up. At leaf `t`, `dsu` holds
exactly the edges alive at time `t`. Total $O(q log q log n)$.

Converting add/remove operations into intervals (assumes the same edge is never
alive twice at once):

```cpp
map<ii, int> start; // NOTE: {min(u, v), max(u, v)} -> time added
// "+ u v" at time t: start[e] = t;
// "- u v" at time t: st.add_edge(start[e], t - 1, u, v);
//                    start.erase(e);
// NOTE: after all q operations, close the edges still alive
for (auto [e, s] : start) st.add_edge(s, q - 1, e[0], e[1]);
st.run([&](int t) { ans[t] = st.dsu.comps; });
```

The same idea works for any structure that supports undo, e.g., bipartiteness
with the weighted DSU (no path compression, plus rollback).

#sourcefile(DSU_COLOR, "dsu/segtree_on_time.cpp", showrange: (3, INFI))

== Weighted Variant

Handles facts of the form $h_x - h_y = d$ for unknown values $h$. `add_fact`
returns `false` if the fact contradicts the earlier ones. `diff(x, y)` returns
$h_x - h_y$, or `nullopt` if it is not known yet. Example: "x is d cm taller than
y", find the first wrong statement.

For parity facts ("same" = 0, "different" = 1), follow the comment at the top.
Use it to check if a graph is still bipartite after each added edge: every edge
says "different".

#sourcefile(DSU_COLOR, "dsu/weighted_dsu.cpp", showrange: (3, INFI))

== Persistent Variant

Check if two nodes are connected at some point in time, e.g., binary search for the
first time they become connected. `unite` must be called with non-decreasing times;
there is no path compression, so `find` runs in $O(log n)$.

#sourcefile(DSU_COLOR, "dsu/persistent_dsu.cpp", showrange: (3, INFI))

== Kruskal Reconstruction Tree

This data structure stores the tree formed across `unite` operations. The leaves
are the original nodes; each successful `unite` creates a new node (indices
$n, n+1, dots$) with the two old roots as its `child`ren, and `weight` stores the
weight of that edge. Adding edges in increasing order of weight (Kruskal), the
minimum possible maximum edge on a path between `u` and `v` is `weight[lca(u, v)]`,
and the nodes reachable from `u` using edges $<= w$ form the subtree of the highest
ancestor of `u` with `weight` $<= w$. The final root is `find(0)` (if connected).

#sourcefile(DSU_COLOR, "dsu/krt.cpp", showrange: (3, INFI))

= Sorting

== Ranges

Prefer a projection (the third argument) over a handwritten comparator.

```cpp
R::sort(a, greater{});           // NOTE: descending
R::sort(a, {}, &Item::w);        // NOTE: by a member
R::stable_sort(a, {}, &Item::w); // NOTE: ties keep their order
R::nth_element(a, B(a) + k);     // NOTE: a[k] = k-th smallest, O(n)
// NOTE: by a key, here w descending then id ascending
R::sort(a, {}, [](auto &p) { return pair{ -p.w, p.id }; });
```

== Custom `struct`/`class`

Suppose we have some custom `struct` representing fractions. Defaulting `==` and
defining `<=>` gives all six comparisons, which is enough for `sort`, `set`, `map`,
etc. Comparisons are done in `__int128` to avoid overflow.

#sourcefile(SORTING_COLOR, "sorting/fraction_example.cpp", showrange: (3, INFI))

== Inversions Count

An array's _inversions count_ refers to the number of adjacent swaps required
to sort an array. It can be computed via a modified merge sort in $O(n log n)$,
which has the side effect of sorting the array.

#sourcefile(SORTING_COLOR, "sorting/inversions.cpp", showrange: (3, INFI))

= Matching

== Maximum Cardinality Bipartite Matching (MCBM)

A maximum matching contains as many edges of a graph $G$ as
possible such that each vertex is part of at most one edge of
the subset. The following is the Hopcroft-Karp algorithm, which runs in
$O(E sqrt(V))$. Assume that `0 <= u < lsize` and `0 <= v < rsize`.

#sourcefile(MATCHING_COLOR, "matching/hopcroft_karp.cpp", showrange: (3, INFI))

=== Minimum Vertex Cover

Given a _maximum_ matching, you can retrieve the _minimum vertex cover_ (the smallest
set of vertices that includes at least one endpoint of every edge) by König's
theorem. Direct matched edges from right to left and all other edges from left to
right, then search from every unmatched left vertex. The cover consists of the
unvisited left vertices and the visited right vertices. Its complement is a
_maximum independent set_.

Note that some problems also have situations where there are isolated nodes (degree zero) that have
to be taken.

#sourcefile(MATCHING_COLOR, "matching/min_vertex_cover.cpp", showrange: (3, INFI))

=== Kuhn's Algorithm

Same input and output as `hopcroft_karp`, but shorter and slower: $O(V E)$, fine
up to about $10^8$. For each left vertex `u`, a DFS looks for a free right vertex.
If the right vertex is taken, it tries to move its partner somewhere else.

*Weight trick.* Suppose each left vertex has a weight (e.g., a profit), and you
want the matched left vertices to have the largest total weight. Try the left
vertices from heaviest to lightest: replace the last loop with
`for (int u : order) seen.assign(rsize, false), dfs(u);` where `order` is sorted
by weight, heaviest first. This works because a vertex that gets matched never
becomes unmatched later. The result is still a maximum matching. Hopcroft-Karp
cannot do this.

#sourcefile(MATCHING_COLOR, "matching/kuhn.cpp", showrange: (3, INFI))

== Perfect Matching

A perfect matching is one where every vertex is included in exactly one edge of the
matching. The following implementation (Hungarian algorithm) assigns each of the `n`
rows a distinct column out of `m >= n`, minimizing the total cost. To obtain the
maximum weight variant, negate all the costs (and the answer).

#sourcefile(MATCHING_COLOR, "matching/min_weight_perfect_matching.cpp", showrange: (3, INFI))

== General Matching

Maximum matching in any undirected graph, not just bipartite ones (Edmonds'
blossom algorithm). Odd cycles are what make this harder, and the algorithm
handles them by shrinking each one into a single vertex. Runs in $O(V^3)$, which
is fast in practice (under 0.1 s for $V = 1000$). The matching size is the number
of `u` with `match[u] != -1`, divided by 2.

#sourcefile(MATCHING_COLOR, "matching/general_matching.cpp", showrange: (3, INFI))

== Useful Facts

$|S|$ means the number of vertices in a set $S$. $V$ is the number of vertices.

- *König* (bipartite only): max matching = min vertex cover.
- *Max independent set* (largest set of vertices with no edge between any two
  of them, bipartite only): $V$ - max matching. It is every vertex that is not
  in the min vertex cover.
- *Min edge cover* (fewest edges touching every vertex, any graph): $V$ - max
  matching. Needs no isolated vertices. To build it, take the matching, then add
  one edge for every unmatched vertex.
- *Hall* (bipartite): every left vertex can be matched iff for every set $S$ of
  left vertices, the number of right vertices next to $S$ is at least $|S|$.
- *Min path cover in a DAG* (fewest paths covering every vertex, no shared
  vertices): make a bipartite graph with a left and a right copy of every
  vertex. For every edge $u -> v$, connect left $u$ to right $v$. The answer is
  $V$ - max matching. If paths may share vertices, first add an edge $u -> v$
  whenever $v$ is reachable from $u$.

= Square Root Decomposition

Split the array `a` into chunks of size `block` and keep an aggregate (`sum`) per
chunk. A query walks the partial chunks element by element and the full chunks
via `sum`. A good value for `block` is around $sqrt(n)$.

#sourcefile(SQRT_COLOR, "sqrt_decomposition/sqrt_query.cpp", showrange: (3, INFI))

== Mo's Algorithm

Answer offline range queries by sorting them by `(l / block, r)` (with `r` reversed on
odd blocks), then moving a window `[cl, cr]` between consecutive queries. Total
cost is $O((n + q) sqrt(n))$ calls to `add`/`del`; pick `block` $approx n / sqrt(q)$.

#sourcefile(SQRT_COLOR, "sqrt_decomposition/mo.cpp", showrange: (3, INFI))

= Treap

Both treaps below share the same layout. Always reassign the root, e.g.,
`root = insert(root, ...)`. To add an aggregate (e.g., subtree sum) or a lazy tag:

- *Aggregate:* add a field to `Node` (set it in the constructor), a null-safe
  getter like `size`, and recompute it in `pull` from the node and its children.
- *Lazy tag:* add a field to `Node` holding the identity (`0` for add). The tag
  means "my children still owe this"; the node itself is already updated.
- `apply(t, tag)`: update `t`'s own value _and_ its aggregate for the whole
  subtree (e.g., `sum += add * size`), then combine `tag` into `t`'s tag.
- `push(t)`: `apply` the tag to both children, then reset it to the identity.
  Call it before reading or changing `t->l` or `t->r`.
- `pull(t)`: call it after `t->l` or `t->r` changed. `split` and `merge`
  already call `push` and `pull` in the right places.

== Implicit Variant

Elements are ordered by their (zero-indexed) position, so `split(t, k)` puts the
first `k` elements on the left. The snippet supports lazy range addition, range
reversal, range sum and range min. Range operations go through `on_range`, e.g.,
`root = on_range(root, l, r, [&](Node *t) { apply(t, x, false); })`.

How `on_range(root, l, r, f)` works: it cuts out positions `[l, r]` as a small
treap, calls `f` on that small treap, then glues everything back and returns the
new root. Inside `f`, positions start at 0 again. `apply(t, 0, true)` means
"add 0 and reverse", i.e. just reverse.

`first_min(t)` returns the position of the smallest value in `t`, even after
reversals. It must `push` before going left or right, or a pending reversal sends
it the wrong way.

Example: sort the array using only "reverse a range". For each `i`, find where the
minimum of `[i, n - 1]` is, then reverse from `i` to there.

```cpp
F(i, 0, n) { // NOTE: sorts using only range reversals
  int pos;
  // NOTE: first_min counts from the start of [i, n - 1], so add i
  root = on_range(root, i, n - 1, [&](Node *t) {
    pos = i + first_min(t);
  });
  // NOTE: reversing [i, pos] moves that minimum to index i
  root = on_range(root, i, pos, [](Node *t) { apply(t, 0, true); });
}
```

#sourcefile(TREAP_COLOR, "treap/implicit.cpp", showrange: (3, INFI))

== Explicit Variant

Elements are ordered by value, like a `multiset`, so `split(t, x)` puts the values
`< x` on the left. Use it when you need to split or merge sets by value, or add to
a range of values. For a plain sorted set, the order statistic tree is simpler.

- Count values in `[lo, hi]`: `on_range(root, lo, hi, [&](Node *t) { cnt = size(t); })`.
- Add `d` to values in `[lo, hi]`: `on_range(..., [&](Node *t) { apply(t, d); })`.

_Warning:_ the values must stay sorted. Adding to a range is only safe if the
changed values cannot pass the values outside the range, e.g., adding `d >= 0`
to every value `>= lo` (use `hi = OO`), or adding to the whole treap.
For example, values `1 5 6`, adding `10` to `[1, 5]` gives `11 15 6`, which is broken.

#sourcefile(TREAP_COLOR, "treap/explicit.cpp", showrange: (3, INFI))

== Cartesian Tree

We may also construct it from an array, assuming no further updates to the array
are required. The minimum is the `root`, each subtree corresponds to a contiguous
subarray, and the `parent` of an element is the larger of its nearest smaller
neighbours on both sides. For equal values, the leftmost one is the ancestor.

#sourcefile(TREAP_COLOR, "treap/cartesian_tree.cpp", showrange: (3, INFI))

= Graphs

All snippets are zero-indexed. Functions taking `edges` (a list of `{u, v}`) refer
to an edge by its index in that list, which handles multi-edges correctly.

== Cycle Retrieval

In problems where `nxt[i]` represents the next "jump" from position `i` (a
_functional graph_), the following snippet finds all cycles in $O(n)$, listed in
jump order.

#sourcefile(GRAPH_COLOR, "graphs/cycle.cpp", showrange: (3, INFI))

== Diameter

Run a BFS from any node, then from the furthest node `u` found, then from the
furthest node `v` found again: `u`-`v` is a diameter. The furthest distance from a
node `x` to some other node is `max(dist(u, x), dist(v, x))`. For weighted trees,
replace the BFS with a DFS accumulating weights.

#sourcefile(GRAPH_COLOR, "graphs/diameter.cpp", showrange: (3, INFI))

== Bridges

A _bridge_ is an edge of a graph whose deletion increases the graph's number of
connected components. `low[u]` is the earliest `tin` reachable from the subtree of
`u` using at most one back-edge. The tree edge to `v` is a bridge iff
`low[v] > tin[u]`. Skipping the parent _edge_ (not the parent vertex) keeps
parallel edges correct. The _2-edge-connected components_ are the components left
after deleting all bridges.

#sourcefile(GRAPH_COLOR, "graphs/bridges.cpp", showrange: (3, INFI))

=== Bridges While Adding Edges (Offline)

Counts the bridges after each edge is added. All edges must be known in advance.
Build a spanning forest from the edges in the order they are added. An edge in the
forest is a new bridge. Any other edge closes a cycle, so the forest edges on its
path stop being bridges. `head` skips edges that are already dead, so the total
is $O((n + m) alpha(n))$. Uses `DSU` from above.

For edge _deletions_, reverse time. List the edges that are never deleted first,
then the deleted ones from last deleted to first deleted. The answer after
deleting `k` edges is the value returned by `add(m - k - 1)` (0 if `k = m`).

#sourcefile(GRAPH_COLOR, "graphs/incremental_bridges.cpp", showrange: (3, INFI))

== Cut Vertices

When a _cut vertex_ is removed, the number of connected components increases.
A non-root `u` is a cut vertex iff some child `v` has `low[v] >= tin[u]`; a root is
one iff it has at least two DFS children.

#sourcefile(GRAPH_COLOR, "graphs/cut_vertices.cpp", showrange: (3, INFI))

=== Block-Cut Tree

A _block_ is a maximal part of the graph with no cut vertex inside it. Two blocks
share at most one vertex, and that vertex is a cut vertex. The tree joins each
block to all of its vertices. It has fewer than $2n$ nodes.
- `u` is a cut vertex iff `S(tree[u]) >= 2`.
- For `w` different from `u` and `v`: every `u`-`v` path passes through `w` iff
  `w` is on the tree path from `u` to `v`. Check it with `Lift` on the tree:
  `dist(u, w) + dist(w, v) == dist(u, v)`.
- Two vertices lie on a common simple cycle iff they share a block with at
  least 3 vertices (no multi-edges).

#sourcefile(GRAPH_COLOR, "graphs/block_cut_tree.cpp", showrange: (3, INFI))

== Edge Cactus

Every edge belongs to at most one cycle. In a DFS tree, every cycle is exactly one
back-edge plus the tree path it jumps over, so each back-edge yields one cycle.

#sourcefile(GRAPH_COLOR, "graphs/edge_cactus.cpp", showrange: (3, INFI))

== Eulerian Paths/Circuits

An _undirected_ graph has an Eulerian circuit iff every vertex has _even_ degree
and all edges are in one component; it has an Eulerian path iff additionally
exactly zero or two vertices have odd degree, and the path starts at one of them.

A _directed_ graph has an Eulerian circuit iff in-degree equals out-degree for
every vertex (plus connectivity); it has an Eulerian path iff the start vertex has
`out - in = 1`, the end vertex has `in - out = 1`, and all others are balanced.

The snippet checks the degree conditions for the given `src` and connectivity
(via the length of the result), so pick `src` as an odd/start vertex when one
exists. For a circuit, check that the path ends at `src`. Self-loops are fine.

How the stack works (Hierholzer):
- Look at the top `u` of the stack.
- If `u` has an unused edge, mark it used and push the other end.
- Otherwise `u` is stuck. Pop it and append it to `path`.
- At the end, `path` holds the answer in reverse.
A stuck vertex is finished, so it is safe to write it down. Detours found later
get spliced in at the right place automatically.

#sourcefile(GRAPH_COLOR, "graphs/eulerian_path.cpp", showrange: (3, INFI))

== Binary Lifting

`up[k][u]` is the $2^k$-th ancestor of `u`. Answers $k$-th ancestor, LCA and
distance queries in $O(log n)$. For path min/max/sum, use `ValueAncestor` below.

#sourcefile(GRAPH_COLOR, "graphs/binary_lifting.cpp", showrange: (3, INFI))

=== Path Queries

Same as `Lift`, plus `agg[k][u]`: the `op` of `u` and the $2^k - 1$ nodes above
it. `query(u, v)` is `op` over every node on the path, both ends included, in
$O(log n)$. `op` can be min, max, sum, gcd, xor, etc. Set `ID` to match: `max()`
for min, `0` for sum and xor. There are no updates. Use HLD for those.

For edge weights (e.g., max edge on a path in an MST), store each edge's weight at
its child end. Each tree is rooted at its smallest node. Then skip the LCA: in `query`, return `res` when `u == v`, and
drop `agg[0][up[0][u]]` from the last line.

#sourcefile(GRAPH_COLOR, "graphs/value_ancestor.cpp", showrange: (3, INFI))

=== Virtual Tree

For many queries that each mark `k` nodes (sum of `k` bounded): keep only the
marked nodes and their pairwise LCAs (where their paths meet), at most $2k - 1$
nodes. Link each to its nearest kept ancestor and run the tree DP on that. A
chain of dropped nodes becomes one edge of length `depth[u] - depth[p]`.
- `tin[u]` = DFS entry time (`tin[u] = timer++` on entry). A subtree is one
  block of consecutive `tin`.
- Sort the marked nodes by `tin`. Every pairwise LCA is the LCA of some
  neighbouring pair, so add those $k - 1$ LCAs, then sort and dedup again. The
  parent of each node is the LCA of it and the node just before it.
- The top node is the LCA of all marked nodes. Add the root if the DP needs it.
  Reset only the kept nodes after each query, not a size-`n` array.

_Distinct colours in every subtree:_ for each colour, sort its nodes by `tin`.
Put $+1$ on each node and $-1$ on the LCA of each neighbouring pair. The answer
for `u` is the sum over its subtree (a `tin` range). Why: the colour's nodes
inside the subtree are a run $v_l, ..., v_r$, giving $r - l + 1$ plus ones and
$r - l$ minus ones. The LCAs with nodes outside lie above `u`. So each colour
counts once. With colour updates, keep a `set` per colour ordered by `tin` and a
Fenwick tree. A change only touches the node's neighbours in its set.

== Heavy Light Decomposition

Each path is split into $O(log n)$ contiguous ranges of positions, so path queries
become $O(log n)$ segment tree queries (total $O(log^2 n)$). Usage example, with
`seg` indexed by `pos`:
`h.path(u, v, [&](int l, int r) { ans = max(ans, seg.query(l, r)); });`.

#sourcefile(GRAPH_COLOR, "graphs/hld.cpp", showrange: (3, INFI))

== Tree Hashing

Two rooted trees are isomorphic iff they get the same id. Each node's id is
given by the sorted list of its children's ids, so there are no collisions;
the total cost is $O(n log n)$. For unrooted trees, root at the centroid(s)
instead: there are at most two of them, so compare the sorted lists of ids.

#sourcefile(GRAPH_COLOR, "graphs/tree_hashing.cpp", showrange: (3, INFI))

A node's id is a label for the sorted list of its children's ids. A new list gets
the next free number. Example: edges 0-1, 0-2, 2-3, root 0, fresh `ids`:
- Node 1 is a leaf. Its list is `[]`, which is new, so it gets id 0.
- Node 3 is a leaf. `[]` is already known, so it also gets id 0.
- Node 2 has one child of id 0. `[0]` is new, so it gets id 1.
- Node 0 has children of ids 0 and 1. `[0, 1]` is new, so it gets id 2.

Usage. Keep _one_ `ids` map for everything you compare. Ids from different maps
mean nothing to each other.
```cpp
map<V<int>, int> ids;
// NOTE: rooted trees a (root 0) and b (root 3): same shape?
bool same = tree_id(a, 0, ids) == tree_id(b, 3, ids);
// NOTE: unrooted trees: compare the vectors
bool same2 = unrooted_id(a, ids) == unrooted_id(b, ids);
// NOTE: group many unrooted trees by shape
map<V<int>, int> groups;
for (auto &t : trees) groups[unrooted_id(t, ids)]++;
// NOTE: S(groups) = number of different shapes
```
- With a fresh `ids`, after one `tree_id` call, `S(ids)` is the number of
  different subtree shapes in that tree.
- To compare subtrees inside one tree (e.g., "which nodes have the same subtree
  shape"), store the id of every node: save the return value into `id[u]` inside
  `dfs`.
- `unrooted_id` needs a connected tree.

== Centroid Decomposition

Every path in the tree passes through the highest centroid on it, and each node
has $O(log n)$ centroid ancestors. A typical pattern for "nearest marked node"
style queries: on update, loop over `anc[u]` and update `best[c]` with `d`; on
query, take the minimum of `best[c] + d` over `anc[u]`.

#sourcefile(GRAPH_COLOR, "graphs/centroid_decomposition.cpp", showrange: (3, INFI))

== Strongly Connected Components

Kosaraju. `comp[u]` numbers the components in topological order, so every edge
`u -> v` has `comp[u] <= comp[v]`. To build the condensation DAG, add an edge
`comp[u] -> comp[v]` for every edge with `comp[u] != comp[v]`. It may have
duplicate edges.

#sourcefile(GRAPH_COLOR, "graphs/scc.cpp", showrange: (3, INFI))

== 2-SAT

`add_clause(u, a, v, b)` adds the clause $(x_u = a) or (x_v = b)$. Other
constraints in terms of clauses:
- $x_u = a$: `add_clause(u, a, u, a)`.
- $x_u => x_v$: `add_clause(u, 0, v, 1)`.
- $x_u xor x_v$: `add_clause(u, 0, v, 0), add_clause(u, 1, v, 1)`.

`solve` returns an assignment, or `nullopt` if none exists. Uses `scc` from above.

#sourcefile(GRAPH_COLOR, "graphs/two_sat.cpp", showrange: (3, INFI))

== Dominator Tree

Fix a start node `src` in a directed graph. `d` _dominates_ `u` if every path from
`src` to `u` passes through `d`. It is like cut vertices, but for directed graphs.
The dominators of `u` form a chain: `u`, `idom[u]`, `idom[idom[u]]`, ..., `src`.
So the `idom` links form a tree rooted at `src`, and `d` dominates `u` iff `d` is
an ancestor of `u` in that tree.
- Nodes every `src` to `t` path must pass through: walk up from `t`.
- Number of nodes that `u` dominates: the subtree size of `u`.

#sourcefile(GRAPH_COLOR, "graphs/dominator_tree.cpp", showrange: (3, INFI))

== Small-To-Large Merging

Instead of building each node's set from scratch, reuse the largest child's set
and insert the smaller ones into it. Each element moves $O(log n)$ times, for a
total of $O(n log^2 n)$. Swapping two `set`s is $O(1)$. The following snippet
solves CSES's Distinct Colors (the number of distinct colors in each subtree).

#sourcefile(GRAPH_COLOR, "graphs/small_to_large.cpp", showrange: (3, INFI))

== Useful Facts

- _Cayley:_ there are $n^(n-2)$ labelled trees on $n$ vertices.
- _Even subgraphs:_ the number of edge subsets where every vertex has even degree
  is $2^(m - n + c)$, where $c$ is the number of components. $m - n + c$ is the
  number of non-tree edges of a DFS.
- _Borůvka MST:_ each round, every component picks its cheapest outgoing edge.
  Add all of them and merge. There are $O(log n)$ rounds. Useful when the edges are
  implicit (e.g., the weight is a formula like `a[u] ^ a[v]`), as long as you can
  find the cheapest outgoing edge fast. Break ties by edge id, or cycles can form.
- _Knight's tour:_ always move to the square with the fewest onward moves.
- _Coloring with $k$ colors (backtracking):_ color vertices from largest degree
  to smallest. At each vertex, only try colors up to `max_used + 1`. The unused
  colors are all the same, so trying more of them is wasted work. To find the
  minimum $k$, try $k = 1, 2, dots$ one by one instead of binary search.

= Flows

== Dinic's Algorithm

Max flow, fast in practice. `add_edge` returns an id for `flow_on`. Calling `max_flow`
again after adding more edges returns the _additional_ flow. To compute a flow from
scratch (e.g., to a new sink), build a fresh `Dinic`. After `max_flow`,
`min_cut()` lists the ids of the edges `u -> v` in a minimum cut, and
`on_source_side(u)` tells which side `u` is on.

#sourcefile(FLOW_COLOR, "flows/dinic.cpp", showrange: (3, INFI))

=== Lower Bounds

Each edge `u -> v` needs `lo <= flow <= cap`. Force `lo` units through every edge
first. Now some nodes get more flow in than out, and some the other way. A new
source `ss` feeds the extra in, and a new sink `tt` drains the extra out. The edge
`t -> s` lets the `s`-`t` flow loop around. If `ss` can't push everything, no
valid flow exists.
```cpp
// NOTE: es = edges {u, v, lo, cap} on nodes 0..n-1
Dinic d(n + 2);
int ss = n, tt = n + 1;
V<ll> ex(n); // NOTE: forced flow in - forced flow out
V<int> ids;
for (auto [u, v, lo, cap] : es) {
  ids.P(d.add_edge(u, v, cap - lo));
  ex[v] += lo, ex[u] -= lo;
}
d.add_edge(t, s, OO); // NOTE: skip for a circulation (no s, t)
ll need = 0;
F(x, 0, n) {
  if (ex[x] > 0) d.add_edge(ss, x, ex[x]), need += ex[x];
  if (ex[x] < 0) d.add_edge(x, tt, -ex[x]);
}
bool ok = d.max_flow(ss, tt) == need; // NOTE: false: impossible
ll ans = d.max_flow(s, t); // NOTE: max s -> t flow, if ok
// NOTE: flow on edge j is es[j].lo + d.flow_on(ids[j])
```

== Min-Cost Flow

`solve(s, t, k)` sends `min(k, max flow)` units with the least total cost. Leave
out `k` for min-cost max-flow. Each round finds one cheapest path, so it is slow
when the flow is huge.

Weighted bipartite matching (left `i`, right `j`):
- Add `s -> i` and `j -> t` with cap 1, cost 0. Add `i -> j` with cap 1, cost `w`.
- `solve(s, t)` gives the cheapest maximum matching. The two sides may have
  different sizes, unlike Hungarian.
- For max weight, use cost `-w` and negate the answer.
- For max weight when not everyone has to be matched, also change
  `dist[t] == OO` to `dist[t] >= 0` in `solve`. It then stops once another path
  would not add weight.
- `i` is matched to `j` iff `flow_on(id) == 1` for the `i -> j` edge.

#sourcefile(FLOW_COLOR, "flows/mcmf.cpp", showrange: (3, INFI))

== Modelling Tricks

- _Several sources or sinks:_ add `ss -> s_i` and `t_i -> tt` with cap `OO`.
- _Undirected edge_ `u`-`v` with cap `c`: `add_edge(u, v, c)` and
  `add_edge(v, u, c)`.
- _Vertex capacity_ `c` on `u`: split `u` into `u_in` and `u_out` (e.g., `u` and
  `u + n`). Edges into `u` go to `u_in`, edges out of `u` leave from `u_out`. Add
  `u_in -> u_out` with cap `c`.
- _Edge-disjoint `s`-`t` paths:_ cap 1 on every edge. The answer is the max flow.
  For vertex-disjoint paths, also split every vertex with cap 1.
- _Project selection:_ project `i` gives profit `p[i]`, machine `j` costs `c[j]`,
  and each project needs some machines (shared machines are paid once). Add
  `s -> i` (cap `p[i]`), `j -> t` (cap `c[j]`), and `i -> j` (cap `OO`) for each
  machine `j` that project `i` needs. Best profit = (sum of all `p[i]`) - max
  flow. Take the projects and machines with `on_source_side`.
- _Only to a different colour:_ node `u` has colour `col[u]` in `0..k-1`, and may
  only send flow to colour nodes of other colours. Instead of $O(n k)$ edges, add
  helper nodes `h[b][0]` and `h[b][1]` for each bit `b < __lg(k) + 1`. Add
  `u -> h[b][1 - bit b of col[u]]` for every `b`, and `h[b][x] -> c` for every
  colour `c` whose bit `b` is `x`. Two colours differ iff they differ in some
  bit, so `u` reaches exactly the other colours. Use cap `OO` on the helper
  edges, and limit `u` with the edge into it (e.g., `s -> u`).

= Sparse Table

$O(n log n)$ build, $O(1)$ queries for _idempotent_ operations (where
`op(x, x) == x`), since the two blocks of a query may overlap. For other
associative ops (sum mod p, matrix product, composing functions, combining
hashes), use `query_log`. It is $O(log n)$ and keeps the order of the blocks.
For plain sums, prefix sums are simpler.

- _Index of the min:_ use `T = pair<ll, int>` holding `{a[i], i}`. `query` then
  returns the leftmost min with its index. With `max`, you get the rightmost max.

#sourcefile(SPARSE_TABLE_COLOR, "sparse_table/rmq.cpp", showrange: (3, INFI))

=== Binary Search On The Table

How far can `r` go from `l` while `[l, r]` stays good? This works when the
property only gets worse as `r` grows. Try jumps from big to small, and take each
jump that keeps it good. It is $O(log n)$ with no outer binary search. Example
with `op` = gcd: the largest `r` with gcd of `a[l..r]` at least `x`.
```cpp
int r = l - 1; // NOTE: [l, r] is good so far
ll cur = 0;    // NOTE: gcd of [l, r], 0 = gcd identity
H(k, S(t.st) - 1, 0) {
  if (r + (1 << k) >= S(a)) continue;
  ll nxt = t.op(cur, t.st[k][r + 1]);
  if (nxt >= x) cur = nxt, r += 1 << k;
}
// NOTE: r is the answer, or l - 1 if even a[l] fails
```

= Fenwick Tree

All variants below are zero-indexed with inclusive ranges, and the `prefix`
functions are half-open. Any invertible operation works (e.g., XOR); for `min`/`max`
use a segment tree.

== One-Dimensional Queries

For range addition with point queries, store the difference array:
`add(l, x), add(r + 1, -x)`, then `a[i] = prefix(i + 1)` (construct with `n + 1`).
`lower_bound` finds the $k$-th smallest element when `a[v]` counts occurrences of `v`.

#sourcefile(FENWICK_COLOR, "fenwick/1d.cpp", showrange: (3, INFI))

== Two-Dimensional Queries

The same difference trick gives rectangle addition with point queries: add `x`
at `(x1, y1)` and `(x2 + 1, y2 + 1)`, `-x` at `(x1, y2 + 1)` and `(x2 + 1, y1)`.

#sourcefile(FENWICK_COLOR, "fenwick/2d.cpp", showrange: (3, INFI))

== Range Addition/Queries

This is a tiny bit faster compared to using lazy segment trees.

#sourcefile(FENWICK_COLOR, "fenwick/range_addition.cpp", showrange: (3, INFI))

== Bit-Packed Variant

For very tight limits when each point is just on or off (e.g., counting points
below a value). Points are packed 64 per word, and the tree only counts whole
blocks of 64. The rest comes from a `popcount`. Setting a point that is already
set does nothing. Use with the pragmas from the introduction.

#sourcefile(FENWICK_COLOR, "fenwick/bit_fenwick.cpp", showrange: (3, INFI))

== Offline Tricks

_Distinct values in_ `[l, r]`: sort the queries by `r`. Sweep `i` from left to
right, and keep a 1 only at the last place each value was seen.
```cpp
// NOTE: qs[r] = list of {l, query id} for queries ending at r
Fenwick f(n);
map<ll, int> last; // NOTE: last index of each value
F(i, 0, n) {
  if (last.contains(a[i])) f.add(last[a[i]], -1);
  f.add(i, 1), last[a[i]] = i;
  for (auto [l, id] : qs[i]) ans[id] = f.query(l, i);
}
```

_Points in rectangles_, when the coordinates are too big for a 2D Fenwick:
compress `y`, then sweep `x`. A rectangle's count is (points with `x <= x2`)
minus (points with `x <= x1 - 1`), both inside `[y1, y2]`.
```cpp
// NOTE: pts = {x, y}, rect id has corners (x1, y1) and (x2, y2)
V<ll> ys;
for (auto [x, y] : pts) ys.P(y);
O(ys);
for (auto &[x, y] : pts) y = R::lower_bound(ys, y) - B(ys);
V<array<ll, 3>> evs; // NOTE: {x, sign, rect id}
F(id, 0, q) {
  evs.P({ x2[id], 1, id }), evs.P({ x1[id] - 1, -1, id });
}
R::sort(evs), R::sort(pts);
Fenwick f(S(ys));
int p = 0;
for (auto [x, sign, id] : evs) {
  while (p < S(pts) && pts[p][0] <= x) f.add(pts[p++][1], 1);
  ll lo = R::lower_bound(ys, y1[id]) - B(ys);
  ll hi = R::upper_bound(ys, y2[id]) - B(ys);
  ans[id] += sign * (f.prefix(hi) - f.prefix(lo));
}
```

= Segment Tree

== RMQ (Iterative)

Short and fast; it can help to avoid TLE. `ID` must satisfy `op(ID, x) == x`
(e.g., `0` for sums, `numeric_limits<T>::min()` for `max`).

#sourcefile(SEGMENT_TREE_COLOR, "segment_tree/rmq_iterative.cpp", showrange: (3, INFI))

=== Walking Down The Tree

`first(l, good)` finds the smallest `i >= l` where `good(op of [l, i])` holds, in
$O(log n)$. It skips whole nodes that stay bad and only goes down into a node
once the answer is inside it. `good` must stay true once it becomes true.
- With sums: `first(0, [&](ll s) { return s >= k; })` is the first prefix with
  sum at least `k`. Values must be non-negative.
- With max: `first(l, [&](ll m) { return m >= x; })` is the first `i >= l` with
  `a[i] >= x`.
- With min: `first(l, [&](ll m) { return m <= x; })` is the first `i >= l` with
  `a[i] <= x`.

=== Custom Nodes

`T` can be any struct, as long as `op` is associative. Example: max subarray
sum. Each node keeps its sum, best prefix, best suffix and best subarray.
```cpp
struct Node {
  ll sum, pre, suf, best; // NOTE: best = max subarray sum
};
// NOTE: inside SegTree<Node>, replace ID and op with these
static constexpr Node ID = { 0, -OO, -OO, -OO };
static Node op(Node x, Node y) {
  return { x.sum + y.sum, max(x.pre, x.sum + y.pre),
           max(y.suf, x.suf + y.sum),
           max({ x.best, y.best, x.suf + y.pre }) };
}
// NOTE: the leaf for value v is { v, v, v, v }
```
If the empty subarray is allowed, take `max(0, query(l, r).best)`.

== RMQ (Recursive, Monoidal)

See the Lazy Propagation section for more examples of monoids.

#sourcefile(SEGMENT_TREE_COLOR, "segment_tree/monoidal_segtree.cpp", showrange: (3, INFI))

== Lazy Propagation (Default: Range Add+Min Query)

#sourcefile(SEGMENT_TREE_COLOR, "segment_tree/monoidal_lazy_segtree.cpp", showrange: (3, INFI))

=== Range Addition/Assignment (Min Query)

#sourcefile(SEGMENT_TREE_COLOR, "segment_tree/monoids_and_update_strategies/range_add_assign_minq.cpp", showrange: (3, INFI))

=== Range Addition/Assignment (Sum Query)

#sourcefile(SEGMENT_TREE_COLOR, "segment_tree/monoids_and_update_strategies/range_add_assign_sumq.cpp", showrange: (3, INFI))

=== Range Addition/Multiplication (Sum Query)

#sourcefile(SEGMENT_TREE_COLOR, "segment_tree/monoids_and_update_strategies/range_add_mult_sumq_mod.cpp", showrange: (3, INFI))

=== Polynomial Queries

Add `[base, base+1, base+2, ...]` to the range `[l, r]`.

#sourcefile(SEGMENT_TREE_COLOR, "segment_tree/monoids_and_update_strategies/polynomial_queries.cpp", showrange: (3, INFI))

=== Range Addition/Assignment (Count Minimums)

`query` returns the minimum value in a range, as well as the corresponding count.

#sourcefile(SEGMENT_TREE_COLOR, "segment_tree/monoids_and_update_strategies/range_add_assign_minfreqq.cpp", showrange: (3, INFI))

== Persistent Segment Tree

Stores every version of the tree; each update creates $O(log n)$ new nodes. To
branch off version `k`, use `roots.P(update(roots[k], pos, val))`. A copy of version
`k` is just `roots.P(roots[k])`.

#sourcefile(SEGMENT_TREE_COLOR, "segment_tree/persistent_tree.cpp", showrange: (3, INFI))

Example: count the values in `[lo, hi]` among `a[l..r]`, online. Version `i`
holds how many times each value appears in `a[0..i-1]`. So the answer is
version `r + 1` minus version `l`.
```cpp
auto vals = a;
O(vals);
PersistentSegTree<ll> t(V<ll>(S(vals))); // NOTE: all counts 0
F(i, 0, n) {
  ll pos = R::lower_bound(vals, a[i]) - B(vals);
  ll cnt = t.query(t.roots[i], pos, pos);
  t.roots.P(t.update(t.roots[i], pos, cnt + 1));
}
auto count = [&](int l, int r, ll lo, ll hi) -> ll {
  ll pl = R::lower_bound(vals, lo) - B(vals);
  ll pr = R::upper_bound(vals, hi) - B(vals) - 1;
  if (pl > pr) return 0;
  return t.query(t.roots[r + 1], pl, pr) -
         t.query(t.roots[l], pl, pr);
};
```

== Merge Sort Tree

Each node stores the sorted values of its range, so it can count the items
$<= x$ within a range. For strictly less, use `lower_bound` in `cnt`.

#sourcefile(SEGMENT_TREE_COLOR, "segment_tree/merge_sort_tree.cpp", showrange: (3, INFI))

== Li Chao Tree

Stores lines `y = m x + b` and answers "min `y` at this `x`" (the lower envelope
of the lines). A line can be added on a range `[lo, hi]` only. Leave out `lo` and
`hi` for a whole line. All query points must be known in advance and passed in
as `xs`. If they are not, but the range is small, pass every integer in it. Each
node keeps the line that wins at its middle. The other line can only win on one
side, so it goes down that side.

To get the max, add `{-m, -b}` and negate the answer. Don't flip the
comparisons, it is easy to miss one. Make sure `m * x + b` fits in `ll`.

Typical use (convex hull trick): `dp[i] = min` over `j < i` of
`dp[j] + (h[j] - h[i])^2 + C`. Expand the square: the part that depends on `j`
is a line in `h[i]`.
```cpp
V<ll> xs = h, dp(n);
O(xs);
LiChao lc(xs);
lc.add(-2 * h[0], h[0] * h[0]);
F(i, 1, n) {
  dp[i] = C + h[i] * h[i] + lc.query(h[i]);
  lc.add(-2 * h[i], h[i] * h[i] + dp[i]);
}
```

#sourcefile(SEGMENT_TREE_COLOR, "segment_tree/li_chao_segments.cpp", showrange: (3, INFI))

= Convolution

Time complexities are $O(n log n)$ unless stated otherwise

== Number Theoretic Transform

`conv(a, b)` returns the product of two polynomials modulo $998244353$.
`conv<P>(a, b)` uses another NTT prime `P`. `conv_any(a, b, m)` works for any
modulus, e.g. $10^9 + 7$, by running 3 primes and combining them with CRT. It is
about 3 times slower. Leave out `m` to get exact results (if they fit in `ll`).

#sourcefile(CONVOLUTION_COLOR, "convolution/ntt.cpp", showrange: (3, INFI))

=== Power Series Operations

#sourcefile(CONVOLUTION_COLOR, "convolution/power_series_ops.cpp", showrange: (3, INFI))

=== Usage Tips

_Counting pair sums:_ square the frequency polynomial. The counts can exceed
the modulus, so use `conv_any`.
```cpp
// NOTE: ways[k] = number of pairs i < j with a[i] + a[j] = k
V<ll> f(mx + 1);
for (ll x : a) f[x]++;
auto ways = conv_any(f, f);
for (ll x : a) ways[2 * x]--; // NOTE: drop i = j
for (ll &w : ways) w /= 2;    // NOTE: {i, j} was counted twice
```
For negative values, add an offset `off` to every value first. The sum `k` is
then at index `k + 2 * off`.

_Multiplying many polynomials:_ one by one can be $O(n^2)$. Always multiply the
two shortest ones instead. That is $O(n log^2 n)$ in total.
```cpp
auto cmp = [](auto &x, auto &y) { return S(x) > S(y); };
priority_queue<V<ll>, V<V<ll>>, decltype(cmp)> pq(cmp, ps);
while (S(pq) > 1) {
  auto x = pq.top();
  pq.pop();
  auto y = pq.top();
  pq.pop(), pq.push(conv(x, y));
}
// NOTE: the product is pq.top()
```

_Matching with wildcards:_ give `?` the value 0 and each letter a value from 1.
The pattern fits at `i` iff $sum_j p_j t_(i+j) (p_j - t_(i+j))^2 = 0$. Expand
the square into 3 convolutions, with `p` reversed. Working mod a prime, there is
a tiny chance of a false match. Use `conv_any` to be exact.
```cpp
// NOTE: ok[i] = p fits in t starting at i, '?' matches anything
auto val = [](char c) -> ll { return c == '?' ? 0 : c - 'a' + 1; };
int n = S(t), m = S(p);
V<V<ll>> tp(4, V<ll>(n, 1)), pp(4, V<ll>(m, 1)); // NOTE: powers
F(e, 1, 4) {
  F(i, 0, n) tp[e][i] = tp[e - 1][i] * val(t[i]);
  F(j, 0, m) pp[e][m - 1 - j] = pp[e - 1][m - 1 - j] * val(p[j]);
}
auto x = conv(pp[3], tp[1]), y = conv(pp[2], tp[2]);
auto z = conv(pp[1], tp[3]);
V<int> ok(n - m + 1);
F(i, 0, n - m + 1) {
  ll k = i + m - 1;
  ok[i] = (x[k] - 2 * y[k] + z[k]) % 998'244'353 == 0;
}
```

== FWHT (AND)

#sourcefile(CONVOLUTION_COLOR, "convolution/bitwise.cpp", showrange: (3, INFI))

== FWHT (General; Slow)

#sourcefile(CONVOLUTION_COLOR, "convolution/fwht_gen.cpp", showrange: (3, INFI))

== GCD

#sourcefile(CONVOLUTION_COLOR, "convolution/gcd.cpp", showrange: (3, INFI))

== LCM

#sourcefile(CONVOLUTION_COLOR, "convolution/lcm.cpp", showrange: (3, INFI))

== Disjoint Subset Convolution

Computes $C_k = sum_(i or j = k, i and j = 0) A_i B_j$ in $O(n log^2 (n))$

#sourcefile(CONVOLUTION_COLOR, "convolution/disjoint_subset_conv.cpp", showrange: (3, INFI))

= Math

== Extended Euclidean Algorithm

Finds $x$ and $y$ such that $x a + y b = gcd(a, b)$. If $gcd(a, m) = 1$, the
modular inverse of $a$ is $x mod m$ (normalize with `(x % m + m) % m`). All
solutions are $(x + k b / g, y - k a / g)$.

#sourcefile(MATH_COLOR, "math/extended_euclid.cpp", showrange: (3, INFI))

=== Chinese Remainder Theorem

You know the remainder of a secret `x` when divided by `m1`, and when divided by
`m2`. CRT finds `x`. The answers are exactly `x`, `x + L`, `x + 2L`, ... where
`L = lcm(m1, m2)`, and `crt` returns the smallest one with `L`. Sometimes there
is no answer, e.g. `x = 1 (mod 4)` and `x = 2 (mod 6)`: the first says `x` is
odd, the second says it is even.

Examples:
- A bus comes at minutes 4, 10, 16, ... (`x = 4 (mod 6)`). A train comes at
  minutes 8, 18, 28, ... (`x = 8 (mod 10)`). `crt(4, 6, 8, 10)` gives
  `{28, 30}`: both come at minute 28, then every 30 minutes.
- An answer is too big to compute directly, but you can find it mod a few small
  primes. CRT glues the results back together.
- More than 2 equations: merge them one at a time.
```cpp
ii cur = { 0, 1 }; // NOTE: x = 0 (mod 1) allows any x
bool ok = true;
for (auto [a, m] : eqs) { // NOTE: eqs = list of {a, m}
  auto r = crt(cur[0], cur[1], a, m);
  if (!r) { ok = false; break; } // NOTE: no x works
  cur = *r;
}
// NOTE: eqs {2, 3}, {3, 5}, {2, 7} give cur = {23, 105}
```

#sourcefile(MATH_COLOR, "math/crt.cpp", showrange: (3, INFI))

== Modular Arithmetic

Keep every value in $[0, "MOD")$. Take `% MOD` after every `+` and `*`. Two
values below $10^9$ multiply safely in `ll`, three do not, so write
`a * b % MOD * c % MOD`. `madd(x, y)` does `x += y` and also works when `y` is
negative (subtraction). To divide by `b`, multiply by `mpow(b, MOD - 2)` (needs
a prime `MOD`). If `MOD` $>= 2^(31)$, cast products to `__int128`.

#sourcefile(MATH_COLOR, "math/mod.cpp", showrange: (3, INFI))

=== Binomials

Needs `n < MOD`. For huge `n` with a small prime `p`, use _Lucas:_
`nCk mod p` is the product of `nCk(n_i, k_i)` over the base-`p` digits `n_i`
and `k_i` of `n` and `k` (use `Comb` with `MOD = p`).

#sourcefile(MATH_COLOR, "math/comb.cpp", showrange: (3, INFI))

== Combinatorics

- _Stars and bars:_ the ways to put `n` identical balls into `k` boxes is
  `nCk(n + k - 1, k - 1)`. If every box needs at least one ball, it is
  `nCk(n - 1, k - 1)`. Same as the number of solutions of
  $x_1 + dots + x_k = n$ with all $x_i >= 0$ (or $>= 1$).
- _Catalan:_ $C_n = binom(2n, n) / (n + 1)$: 1, 1, 2, 5, 14, 42, ... It counts
  balanced bracket strings with `n` pairs, binary trees with `n` nodes, paths
  from `(0, 0)` to `(n, n)` with steps right/up that never go above the
  diagonal, and ways to cut a convex polygon with `n + 2` sides into triangles.
- _Derangements_ (permutations with no `p[i] = i`): $D_0 = 1$, $D_1 = 0$,
  $D_n = (n - 1)(D_(n-1) + D_(n-2))$.
- _Inclusion-exclusion:_ to count items with none of the bad properties, take
  the sum over every set `T` of properties of $(-1)^(|T|)$ times the number of
  items that have all properties in `T`.
- _Burnside:_ to count objects up to symmetry (rotations, flips), average over
  all symmetries the number of colourings that the symmetry leaves unchanged.
  Necklaces with `n` beads and `c` colours, up to rotation:
  $1/n sum_(i=0)^(n-1) c^(gcd(i, n))$.

_Stirling numbers of the 2nd kind_ $S(n, k)$: the ways to split `n` different
items into `k` non-empty groups, where the groups have no order. Item `n` either
starts a new group, or joins one of the `k` groups:
$S(n, k) = S(n - 1, k - 1) + k S(n - 1, k)$.

There is also a direct formula, from inclusion-exclusion on the empty boxes
(then divide by $k!$ since the groups have no order):
$S(n, k) = 1/k! sum_(i=0)^k (-1)^i binom(k, i) (k - i)^n$.
It is $O(k log n)$, so it works for huge `n`. For all `k` at once, it is one
convolution of $(-1)^i / i!$ and $i^n / i!$ (use `MOD = 998244353`).
- `n` different balls into `k` different boxes, no box empty: $k! S(n, k)$.
- Ways to split `n` items into any number of groups (Bell numbers):
  $sum_k S(n, k)$.
- _1st kind_ (permutations of `n` with exactly `k` cycles):
  $c(n, k) = c(n - 1, k - 1) + (n - 1) c(n - 1, k)$.
```cpp
V<V<ll>> st(n + 1, V<ll>(n + 1)); // NOTE: st[i][j] = S(i, j)
st[0][0] = 1;
F(i, 1, n + 1) F(j, 1, i + 1) {
  st[i][j] = (st[i - 1][j - 1] + j * st[i - 1][j]) % MOD;
}
// NOTE: one S(n, k) in O(k log n), c must have size >= k
ll stirling(ll n, int k, Comb &c) {
  ll res = 0;
  G(i, 0, k) {
    ll term = c.nCk(k, i) * mpow(k - i, n) % MOD;
    madd(res, i % 2 ? -term : term);
  }
  return res * c.inv_fact[k] % MOD;
}
```
== Number Theory

=== Sieve of Eratosthenes

A linear sieve: every composite is crossed out once, by its smallest prime factor.
It also factorizes any `x <= n` in $O(log x)$. Memory is `4n` bytes for `spf`,
so it is fine up to $n approx 10^7$.

#sourcefile(MATH_COLOR, "math/sieve.cpp", showrange: (3, INFI))

=== Euler's Totient Function

$phi(n)$ counts the positive integers up to $n$ that are coprime to $n$:
$phi(n) = n product_(p | n) (1 - 1 / p)$. Euler's theorem: $a^(phi(m)) equiv 1$
$(mod m)$ when $gcd(a, m) = 1$.

#sourcefile(MATH_COLOR, "math/euler_totient.cpp", showrange: (3, INFI))

We can also compute it using a modified `sieve`.

#sourcefile(MATH_COLOR, "math/sieve_euler_totient.cpp", showrange: (3, INFI))

=== Fast Factorization

Pollard's rho with Miller-Rabin; runs in about $cal(O)(n^(1 / 4))$ time, to be
used sparingly. `is_prime` is also usable on its own.

#sourcefile(MATH_COLOR, "math/fast_factor.cpp", showrange: (3, INFI))

=== Circular Diophantine

Finds one nonnegative integer solution for $x^2 + y^2 = n$ in $O(n^(1/4))$. Runs fast for $n <= 10^18$.

#sourcefile(MATH_COLOR, "math/circle_diophantine.cpp", showrange: (3, INFI))

== Frobenius Number

The _Frobenius number_ is the largest integer that _can't_ be
expressed as a non-negative linear combination of two coprime integers
$p$ and $q$. It is computed as $p q - p - q$.

== Games

- _Sprague-Grundy:_ a position's grundy value is the mex (smallest missing
  non-negative number) of the grundy values of the positions you can move to. A
  position is losing for the player to move iff its value is 0. For several
  independent games played together, xor their values. Nim: a pile of size `x`
  has value `x`.
- _Moore's Nim-k_ (each move takes from up to `k` piles): the player to move
  loses iff, for every bit, the number of piles with that bit set is divisible
  by `k + 1`.
- _Nim, plus a move that takes the same amount from every pile:_ for an odd
  number of piles, it is the same as Nim (lose iff the xor is 0). For an even
  number, use DP.

== Matrix

Linear recurrences of order $k$ can be computed in $O(k^3 log n)$ with `mat_pow`,
e.g., Fibonacci: `mat_pow(Mat{ { 1, 1 }, { 1, 0 } }, n)[0][1]`. For
$(min, +)$ products (shortest walks with exactly $n$ edges), replace `madd` and
`*` in `operator*` and the identity in `mat_pow`.

#sourcefile(MATH_COLOR, "math/matrix.cpp", showrange: (3, INFI))

== XOR Basis

Keeps a small set of numbers (at most 63) whose subset xors are exactly the
subset xors of everything inserted. It is Gaussian elimination over bits.

Examples:
- Max xor of a subset of `a`: insert all, then `max_xor()`.
- Number of subsets of `a` (size `n`) with xor `x`: `2^(n - rank)` if
  `can_make(x)`, else 0. The number of different subset xors is `2^rank`.
- Max xor of a walk from `s` to `t` (edges may repeat): the answer is
  `d[s] ^ d[t]` xor any set of cycles. Take `d` from a DFS tree, and insert the
  xor of every cycle.
```cpp
V<ll> d(n, -1); // NOTE: xor from vertex 0 along the DFS tree
XorBasis xb;
auto dfs = [&](this auto &&dfs, int u) -> void {
  for (auto [v, w] : adj[u]) {
    if (d[v] == -1) d[v] = d[u] ^ w, dfs(v);
    else xb.insert(d[u] ^ d[v] ^ w); // NOTE: a cycle
  }
};
d[0] = 0, dfs(0);
ll ans = xb.max_xor(d[s] ^ d[t]);
```
For vectors longer than 63 bits (e.g., parity of each prime's exponent), use
`bitset` rows with the same idea.

#sourcefile(MATH_COLOR, "math/xor_basis.cpp", showrange: (3, INFI))

== Linear Algebra

Useful for dealing with systems of equations. Operations are assumed to be done in modulo $p$. Formally, operands are elements of $M_(i times j) (bb(Z) slash p bb(Z))$. Set $p = 2$ for XOR.

#sourcefile(MATH_COLOR, "math/matrix-tools.cpp", showrange: (3, INFI))

== Hyperbola Techniques

=== Mobius Function

Denoted as $mu(n)$, $mu: bb(N) arrow {-1, 0, 1}$. It is defined as $0$ if $n$ is not squarefree, $1$ if it is squarefree and has an even number of prime divisors, and $-1$ if it is squarefree with an odd number of prime divisors.

#sourcefile(MATH_COLOR, "math/mobius-sieve.cpp", showrange: (8, 37))

=== Mobius Inversion

A useful formula for computing sums of functions evaluated at divisors:

$ f(n) = sum_(g | n) h(g) arrow.l.r h(n) = sum_(g | n) mu(n) f(n / g) $

=== Hyperbola Technique: Normal Form

Consider sums of the form $f(n) = sum_(1 <= x <= n) g(x) h(floor(n / x))$.

We observe that the size of $chevron.l n chevron.r = {floor(n / x) | x in [1, n] inter bb(Z)}$ is $O(sqrt(n))$.

Furthermore, $floor(n / x) = v arrow.l.r floor(n / (v + 1)) < x <= floor(n / v)$. Thus, we can compute the sum above in $O(n^(1 / 2))$ time using prefix sums:

$ f(n) = sum_(v in chevron.l n chevron.r) h(v) (G(floor(n / v)) - G(floor(n / (v + 1)))) $

In general, it is possible to compute $f(n) = sum_(1 <= x <= n) g(x) h(floor(n / x^k))$ in $O(n^(1 / (k + 1)))$ time, assuming $G(x)$ can be computed in $O(1)$. This is because the set $chevron.l n chevron.r_k = {floor(n / x^k) | x in [1, n] inter bb(Z)}$ has $O(n^(1 / (k + 1)))$ elements.

#sourcefile(MATH_COLOR, "math/hypertech-normal.cpp", showrange: (10, 26))

=== Hyperbola Technique: Inverse Form

Now, the roles are swapped. We know $f$ but do not know $h$ in the following equation:

$ f(n) = sum_(1 <= x <= n) h(floor(n / x)) $

This occurs when, for instance, we try to compute the number of lattice points in the first quadrant such that $max(x, y) <= n$ that are visible from the origin (i.e., no other points lie on the line segment between this point and the origin). The number of visible lattice points is given by:

$ h(n) = sum_(1 <= x <= n) sum_(1 <= y <= n, gcd(x, y) = 1) 1 $

Let $f(n) = sum_(1 <= x <= n) sum_(1 <= y <= n) 1 = n^2$. Thus:

$ f(n) = sum_(1 <= g <= n) sum_(1 <=x <= n) sum_(1 <= y <= n, gcd(x, y) = g) 1 $
$ = sum_(1 <= g <= n) sum_(1 <= g x' <= n) sum_(1 <= g y' <= n, gcd(g x', g y') = g) 1 $
$ = sum_(1 <= g <= n) sum_(1 <= x' <= n / g) sum_(1 <= y' <= n / g, gcd(x', y') = 1) 1 $
$ = sum_(1 <= g <= n) h(n / g) $

We can compute $h$ in $O(n^(3 / 4))$ through a DP-like process accelerated with the normal-form hyperbola technique. Note that the values of $h$ required are exactly those in $chevron.l n chevron.r$.

$ h(n) = f(n) - sum_(2 <= g <= n) h(n / g) $

We can do better using a sieve technique (can't implement this rn): $O(n^(2 / 3) (log(n))^(1 / 3))$

The implementation is shown in the next section.

=== Mertens Function

One can use the identity $1(n) = sum_(1 <= g <= n) M(n / g)$ to compute the Mertens Function, the partial sum of the Mobius Function.

This allows us to compute $f$ given $h$ for the following case, as follows:

$ h(n) = sum_(1 <= x <= n) mu(x) f(n / x) arrow.l.r f(n) = sum_(v in chevron.l n chevron.r) h(v) [M(floor(n / v)) - M(floor(n / (v + 1)))] $

Implementation is shown below:

#sourcefile(MATH_COLOR, "math/hypertech-inverse.cpp", showrange: (14, 56))

== Geometry

=== Points And Segments

Everything uses exact integers. `a.cross(b, c)` is positive if `a -> b -> c`
turns left (counter-clockwise), negative if it turns right, and 0 if the three
points are on one line. It is also twice the signed area of triangle `abc`.
`check_inter` counts touching ends and overlapping collinear segments, and also
works when a segment is a single point.

#sourcefile(MATH_COLOR, "math/segments.cpp", showrange: (3, INFI))

=== Point In Polygon

Cast a ray from `p` to the right and count how many edges it crosses: odd means
inside. Each edge uses a half-open `y` range, so a ray through a vertex is not
counted twice. Points on an edge are checked first.

#sourcefile(MATH_COLOR, "math/polygon.cpp", showrange: (3, INFI))

=== Convex Hull

The convex hull is the _smallest convex polygon_ that contains all the given
points. This implementation uses the monotone chain algorithm: sort the points,
then build the lower hull from left to right and the upper hull from right to
left, popping points that do not turn left. Runs in $O(n log n)$.

The hull is returned counter-clockwise (reverse it for clockwise). Collinear points
on the boundary are dropped unless `keep_collinear` is set. Duplicates are removed
first, so they need no special handling. Uses `Point` from above.

#sourcefile(MATH_COLOR, "math/convex_hull.cpp", showrange: (3, INFI))

=== Farthest Pair

The farthest two points are both on the convex hull. Walk around the hull with
two pointers (_rotating calipers_): for each edge `i`, move `j` forward while it
gets further from that edge. `j` only goes around once, so it is $O(n)$ after
the hull. Returns the _squared_ distance.

#sourcefile(MATH_COLOR, "math/farthest_pair.cpp", showrange: (3, INFI))

=== Closest Pair

Sweep the points by `x`. Keep the points whose `x` is within the best distance
`d` so far, in a set sorted by `y`. A new point only needs to check the points
with `y` in `[y - d, y + d]`, and there are only a few of those. Returns the
_squared_ distance. Points are `ii = {x, y}`.

#sourcefile(MATH_COLOR, "math/closest_pair.cpp", showrange: (3, INFI))

=== Polygon Center
Center of Mass of Polygon. $O(n)$

#sourcefile(MATH_COLOR, "math/polygoncenter.cpp", showrange: (1, INFI))

=== Polygon Cut
Return Polygon with left side w.r.t. directed segment s->e removed. $O(n)$

#sourcefile(MATH_COLOR, "math/polygoncut.cpp", showrange: (1, INFI))

=== k-d Tree

Nearest neighbour queries, in any number of dimensions `D`. The points are split
in half by `x`, then each half by `y`, and so on, using `nth_element` (no extra
memory). A query searches the side with `q` first, and only checks the other
side if the splitting line is closer than the best answer so far. Fast on
random-looking data, but $O(n)$ per query in the worst case.
- Nearest point to `q`: `kd.nearest(q)`.
- Closest pair: `ckmn(ans, kd.nearest(kd.pts[i], i))` for every `i`. Use the
  index into `kd.pts`, since `build` reorders it.

#sourcefile(MATH_COLOR, "math/kd_tree.cpp", showrange: (3, INFI))

=== Various Geometry Tools

The tools include ways to manipulate and process vectors, such as vector addition, subtraction, dot products, cross products, projection, reflection, rotation, collinear checks, perpendicularity checks, counterclockwise and clockwise checks, and angle computations.

It also includes some basic tools to handle polygons with lattice point coordinates, such as area computations, boundary point counters, and interior point counters.

Some useful formulas:


$ "Refl"_(arrow(u))^(-1) (arrow(x)) = chevron.l arrow(u) dot arrow(x), arrow(u) times arrow(x) chevron.r $

$ "45-degree Rotation (CCW) with scaling: " (x, y) arrow (x - y, x + y) $

$ "45-degree Rotation (CW) with scaling: " (x, y) arrow (x + y, x - y) $

$ "Pick's Theorem: " A = I + B / 2 - 1 $

In the future, try adding line/line intersections, line/circle intersections, subspace intersections, and the like.

#sourcefile(MATH_COLOR, "math/geometry_tools.cpp", showrange: (36, 168))

=== Circle Tools

Should be linear in input size; pseudocode only.
#sourcefile(MATH_COLOR, "math/circle.cpp", showrange: (1, INFI))

=== Minimum Enclosing Circle

Expected $O(n)$ time.

#sourcefile(MATH_COLOR, "geometry/minimum_enclosing_circle.cpp", showrange: (3, INFI))

= Strings

== String Splitting

Because `C++` doesn't offer a `split` function by default, we may have to
write our own sometimes. For a single delimiter, `s | Vs::split(' ')` also works,
but it keeps empty pieces.

#sourcefile(STRING_COLOR, "strings/string_split.cpp", showrange: (3, INFI))

== Hashing

Polynomial hashing modulo the prime $2^61 - 1$ with a random base, so a single
hash is safe against anti-hash tests. To compare substrings of different strings,
hash both: the base is shared.

#sourcefile(STRING_COLOR, "strings/hash.cpp", showrange: (3, INFI))

== Manacher's Algorithm

Computes the length of the longest palindrome around every center in $O(n)$,
odd- and even-length ones alike (`2n - 1` centers).

#sourcefile(STRING_COLOR, "strings/manacher.cpp", showrange: (3, INFI))

== Z-function

The _Z-function_ of a string is an array of length $n$ where the $i$\-th
element is equal to the greatest number of characters starting from
position $i$ that coincides with the first characters of the string. To find a
pattern `p` in `s`, run it on `p + '#' + s` and look for `z[i] >= |p|`.

#sourcefile(STRING_COLOR, "strings/z_function.cpp", showrange: (3, INFI))

== Prefix Function (KMP)

- _Find `t` in `s`:_ run it on `t + '#' + s`. Each `i` with `p[i] == |t|` is a
  match starting at `i - 2|t|` in `s`.
- _Smallest period:_ `k = n - p[n - 1]`. If `n % k == 0`, `s` is its first `k`
  characters repeated. Otherwise no shorter block repeats to give `s`.
- _As an automaton (DP):_ the state is how much of `t` is matched so far. On a
  new character `c`, fall back with `j = p[j - 1]` while `j > 0` and
  `t[j] != c`, then `j++` if `t[j] == c`. E.g., to count strings of length `n`
  that avoid `t`, do DP over (length, `j`) and never let `j` reach `|t|`.

#sourcefile(STRING_COLOR, "strings/kmp.cpp", showrange: (3, INFI))

== Minimal Rotation

A rotation moves some characters from the front to the back: the rotations of
`bca` are `bca`, `cab` and `abc`. The minimal rotation is the smallest one
(`abc`). It is `s.substr(i) + s.substr(0, i)` with `i = min_rotation(s)`. Use it
to check if two cyclic strings (necklaces) are the same up to rotation: compare
their minimal rotations.

#sourcefile(STRING_COLOR, "strings/min_rotation.cpp", showrange: (3, INFI))

== Trie

`prefix_cnt` counts the inserted words passing through a node; summing it along
the path of `s` gives the sum of $"LCP"(s, w)$ over all inserted words $w$.

#sourcefile(STRING_COLOR, "strings/trie.cpp", showrange: (3, INFI))

A binary trie answers "maximum XOR with an inserted value" queries, which gives
the maximum XOR of a subarray via prefix XORs.

#sourcefile(STRING_COLOR, "strings/max_xor_subarray.cpp", showrange: (3, INFI))

== Suffix Array

Sort all suffixes of `s`. `sa` lists their start positions in that order, and
`lcp[i]` is how many characters the `i`-th and `(i+1)`-th suffixes share at the
start. For `banana`: the sorted suffixes are `a`, `ana`, `anana`, `banana`, `na`,
`nana`, so `sa = [5, 3, 1, 0, 4, 2]` and `lcp = [1, 3, 0, 0, 2]`. Every
substring is the start of some suffix, so substring questions become questions
about this sorted list. Built in $O(n log n)$.
- _Occurrences of `t`:_ the suffixes starting with `t` form one block of `sa`
  (`count`).
- _LCP of any two suffixes:_ the min of `lcp` between their ranks (code below).
  In `banana`, suffixes 1 (`anana`) and 3 (`ana`) have ranks 2 and 1, and
  `lcp[1] = 3`, so they share 3 characters. For suffixes of two different
  strings, build on `s + '#' + t`. Then `t[j..]` is suffix `|s| + 1 + j`.
- _Distinct substrings:_ $n(n + 1) / 2 - sum "lcp"$.
- _Longest repeated substring:_ the max of `lcp`.
- _Longest common substring of `s` and `t`:_ build on `s + '#' + t`. The answer
  is the max `lcp[i]` where one of `sa[i]`, `sa[i + 1]` is `< |s|` and the other
  is not.
- _k-th smallest distinct substring:_ go through `i` in order. Suffix `sa[i]`
  adds the new substrings of lengths `lcp[i - 1] + 1` to `n - sa[i]` (take
  `lcp[-1] = 0`). Subtract their count from `k` until `k` fits.

```cpp
SuffixArray sa(s);
SparseTable<int> st(sa.lcp); // NOTE: op = min
auto lcp = [&](int i, int j) -> int { // NOTE: suffixes i and j
  if (i == j) return S(s) - i;
  auto [l, r] = minmax(sa.rank[i], sa.rank[j]);
  return st.query(l, r - 1);
};
// NOTE: compare s[a, a + len) with s[b, b + len) in O(1)
auto cmp = [&](int a, int b, int len) -> int {
  int k = lcp(a, b);
  if (k >= len) return 0; // NOTE: equal
  return s[a + k] < s[b + k] ? -1 : 1;
};
```

#sourcefile(STRING_COLOR, "strings/suffix_array.cpp", showrange: (3, INFI))

=== Rebuilding Strings

`inverse_bwt` undoes the Burrows-Wheeler transform (sort all rotations, keep the
last column). `from_suffix_array` builds a string with a given suffix array.

#sourcefile(STRING_COLOR, "strings/inverse.cpp", showrange: (3, INFI))

== Aho-Corasick Algorithm

Matches many patterns against a text at once in $O(sum |p| dot 26 + |s|)$. It is
KMP for many patterns:
- Put all patterns in a trie. Each node is a prefix of some pattern.
- `link[u]` is the longest proper suffix of `u`'s string that is also a node
  (like `p[i]` in KMP).
- While reading the text, stay at the node for the longest suffix of the text so
  far that is in the trie. If the next character has no trie edge, follow links
  until one has. `build` precomputes this into `nxt`, so each step is $O(1)$.
- `out[u]` = patterns ending exactly at `u`, plus `out[link[u]]` (shorter
  patterns that end at the same place).

Example with the patterns `he`, `she`, `his` and `hers`. `out[she] = 2`, since
when `she` ends, `he` ends too.

#image("strings/aho_corasick.pdf", width: 100%)

```txt
Reading "ushers":
  u: root   s: s   h: sh   e: she (+2, she and he)
  r: she has no r-edge, follow the link to he, then he -r-> her
  s: hers (+1)                                    total = 3
```

Uses:
- _Any pattern in `s`?_ `count(s) > 0`. Total matches: `count(s)`.
- _Matches per pattern:_ mark the node reached after each character of `s`. A
  match at `u` is also a match at every node on its link chain, so push the
  marks up the links, deepest nodes first (reverse BFS order).
```cpp
V<int> end(k); // NOTE: end node of each pattern
F(i, 0, k) end[i] = ac.insert(pats[i]);
ac.build();
V<ll> hits(S(ac.nxt));
int u = 0;
for (char ch : s) u = ac.nxt[u][ch - 'a'], hits[u]++;
for (int v : ac.order | Vs::reverse) hits[ac.link[v]] += hits[v];
// NOTE: pattern i occurs hits[end[i]] times in s
```
- _DP over the automaton:_ the state is the node. E.g., count strings of length
  `n` that contain no pattern (never step into a node with `out > 0`). For huge
  `n`, put the moves in a matrix and use `mat_pow`.
```cpp
int m = S(ac.nxt);
V<ll> dp(m); // NOTE: dp[u] = #strings so far that end at node u
dp[0] = 1;
F(step, 0, n) {
  V<ll> nd(m);
  F(u, 0, m) if (!ac.out[u]) {
    F(c, 0, 26) madd(nd[ac.nxt[u][c]], dp[u]);
  }
  dp = nd;
}
ll ans = 0;
F(u, 0, m) if (!ac.out[u]) madd(ans, dp[u]);
```
- _Scores:_ if pattern `i` is worth `w[i]`, do `out[u] += w` instead of
  `out[u]++` in `insert`. Then the same DP with `max` finds the best string.
- _Other alphabets:_ change `26` and `'a'`.

#sourcefile(STRING_COLOR, "strings/aho_corasick.cpp", showrange: (3, INFI))

= Dynamic Programming

== Classic Recurrences

- _Longest common subsequence:_ `dp[i][j]` for the prefixes `s[0, i)` and
  `t[0, j)`. If `s[i-1] == t[j-1]`, it is `dp[i-1][j-1] + 1`. Otherwise
  `max(dp[i-1][j], dp[i][j-1])`.
- _Edit distance:_ `dp[i][0] = i`, `dp[0][j] = j`, and `dp[i][j]` is the min of
  `dp[i-1][j] + 1` (delete), `dp[i][j-1] + 1` (insert) and
  `dp[i-1][j-1] + (s[i-1] != t[j-1])` (keep or replace).

== Longest Increasing Subsequence

`tail[k]` is the smallest value that an increasing subsequence of length `k + 1`
can end with. A smaller end is always better, since more values can follow it.
`tail` is sorted, so each `x` replaces the first entry `>= x`, or extends `tail`
if there is none. Example, `3 1 4 1 5 9 2 6`: `tail` goes `[3]`, `[1]`, `[1 4]`,
`[1 4]`, `[1 4 5]`, `[1 4 5 9]`, `[1 2 5 9]`, `[1 2 5 6]`, so the answer is 4.
`tail` itself is not always a real subsequence; only its length is the answer.

#sourcefile(DP_COLOR, "dp/lis.cpp", showrange: (3, INFI))

== Knapsack

- _Each item at most once:_ loop the capacity `c` downwards, so the item is not
  used twice in one pass. _Unlimited copies:_ loop upwards.
- _Item `i` up to `cnt[i]` times:_ split the copies into pieces of 1, 2, 4, ...
  plus the rest, e.g. 13 = 1 + 2 + 4 + 6. Every amount from 0 to 13 is a sum of
  some pieces, so a 0/1 knapsack over the pieces is enough. That is
  $O(log "cnt")$ pieces per item instead of `cnt`.
```cpp
V<ll> dp(cap + 1); // NOTE: dp[c] = best value with weight <= c
F(i, 0, n) {
  for (ll left = cnt[i], t = 1; left > 0; left -= t, t *= 2) {
    ll take = min(t, left); // NOTE: pieces 1, 2, 4, ..., rest
    H(c, cap, take * w[i]) {
      ckmx(dp[c], dp[c - take * w[i]] + take * v[i]);
    }
  }
}
```
- _Which sums can a subset make?_ Use a `bitset`, about 64 times faster than a
  `bool` array. The same splitting works for repeated values.
```cpp
bitset<100'001> can; // NOTE: can[s] = some subset sums to s
can[0] = 1;
for (ll x : a) can |= can << x;
```

== SOS DP (Sum Over Subsets)

For every `mask`, `sub[mask]` is the sum of `a[s]` over all submasks `s` of
`mask`. Trying every submask is $O(3^n)$. Instead, add one bit at a time: after
bit `b` is handled, `sub[mask]` covers the submasks that differ from `mask` only
in bits `0..b`. That is $O(n 2^n)$. `sup` does the same for supermasks.

Example: for each `x`, count the array values `y` with `y & x == y` (`y` is a
submask of `x`): set `a[y]` to the count of `y`, then read `sub[x]`. The values
with `x & y == 0` are the submasks of `~x`. Use `-=` instead of `+=` to undo it
(inclusion-exclusion), and `^=` for the xor over submasks.
```cpp
auto sub = a, sup = a; // NOTE: a has size 2^bits
F(b, 0, bits) F(mask, 0, 1 << bits) {
  if (Z(mask, b)) sub[mask] += sub[mask ^ 1 << b];
  else sup[mask] += sup[mask | 1 << b];
}
```

== Divide And Conquer Optimization

Split an array into `k` non-empty parts and minimize the total cost of the parts.
The plain DP is `dp[t][j] = min` over `p < j` of `dp[t-1][p] + cost(p, j)`,
where the last part is `[p, j)`. That is $O(k n^2)$.

Let `opt(j)` be the best `p` for `j`. Often the last cut never moves left as `j`
grows: `opt(j) <= opt(j + 1)`. Then compute the middle `j` first. Every `j` to
its left only needs `p <= opt(mid)`, and every `j` to its right only needs
`p >= opt(mid)`. Each level of the recursion scans $O(n)$ values of `p`, so a
layer is $O(n log n)$.

It holds when long parts cost "more than their pieces", e.g. `cost` = (sum of
the part)#super[2] with non-negative values, or the number of equal pairs inside
the part. If unsure, compare with the plain DP on small random tests.

Example (CSES Subarray Squares): `dnc_opt(n, k, cost)` with
`cost = [&](int l, int r) { ll s = pre[r] - pre[l]; return s * s; }`.

#sourcefile(DP_COLOR, "dp/dnc_opt.cpp", showrange: (3, INFI))

== Knuth Optimization

For interval DPs: `dp[l][r] = min` over `l <= k < r` of
`dp[l][k] + dp[k+1][r] + cost(l, r)`. Example: merge `n` adjacent piles into
one, where merging costs the total size of the merged range. Then
`cost(l, r) = pre[r + 1] - pre[l]`. The plain DP is $O(n^3)$.

Let `opt[l][r]` be the best `k`. If
`opt[l][r - 1] <= opt[l][r] <= opt[l + 1][r]` (the best split moves right when
the range moves right), only try `k` in that range. These ranges add up to
$O(n)$ per length, so the total is $O(n^2)$. It holds for the piles example, and
in general when `cost` is a sum over the range of non-negative values. If
unsure, compare with the plain DP.

#sourcefile(DP_COLOR, "dp/knuth.cpp", showrange: (3, INFI))

== Building Permutations Block By Block

To count permutations with a rule about neighbours, place the values
`1, 2, ..., n` in increasing order. Keep what is placed as a set of _blocks_:
pieces that will sit next to each other in the final answer, but whose order and
gaps are not decided yet. A new value can:
- start a new block on its own,
- stick to one end of an existing block, or
- glue two blocks together (it sits between them).
At the end there must be exactly 1 block. Every value placed before is smaller,
so a rule like "bigger than both neighbours" is easy to check at this moment.

Example: count permutations of `1..n` where neighbours never differ by 1
(`n = 5` gives 14). Value `i` must not touch `i - 1`. So track `e`, the number
of free block ends that touch `i - 1`: 2 if it is alone, 1 if it is at an end, 0
if it is inside. There are `2j` free ends in total. Blocks have no order, so
gluing picks an ordered pair of blocks: `(j + 1) j` ways, minus the pairs that
use an end next to `i - 1`.
```cpp
// NOTE: dp[j][e]: j blocks, e = free block ends touching i - 1
V<array<ll, 3>> dp(n + 2);
dp[0][0] = 1;
G(i, 1, n) {
  V<array<ll, 3>> nd(n + 2);
  G(j, 1, n) F(e, 0, 3) {
    ll all = dp[j - 1][0] + dp[j - 1][1] + dp[j - 1][2];
    if (e == 0) madd(nd[j][2], all); // NOTE: i alone, new block
    // NOTE: stick i to a free end not touching i - 1
    madd(nd[j][1], dp[j][e] * (2 * j - e));
    // NOTE: glue two blocks with i, ordered pair (A, i, B)
    madd(nd[j][0], dp[j + 1][e] * ((j + 1) * j - e * j));
  }
  dp = nd;
}
ll ans = (dp[1][0] + dp[1][1] + dp[1][2]) % MOD;
```

== Open And Close Groups

Split people into teams. A team's penalty is its max minus its min. Count the
ways where the total penalty is at most `x`. Sort `a`. A team's max minus min
is the sum of the gaps `a[i] - a[i - 1]` between its smallest and largest
member. So go through the people in order, and keep `j` teams _open_ (started
but not finished). Moving from `a[i - 1]` to `a[i]`, every open team pays
`a[i] - a[i - 1]`. Now no team needs to remember its min. Person `i` can:
- be a team alone, or join an open team that stays open (`j + 1` ways),
- join an open team and close it (`j` ways), or
- open a new team.
The answer is the count with 0 open teams at the end.
```cpp
// NOTE: dp[j][p]: j open teams, penalty so far p (a is sorted)
V<V<ll>> dp(n + 1, V<ll>(x + 1));
dp[0][0] = 1;
F(i, 0, n) {
  V<V<ll>> nd(n + 1, V<ll>(x + 1));
  ll gap = i ? a[i] - a[i - 1] : 0;
  F(j, 0, n) F(p, 0, x + 1) {
    ll q = p + j * gap; // NOTE: every open team pays the gap
    if (q > x) continue;
    ll w = dp[j][p];
    madd(nd[j][q], w * (j + 1));      // NOTE: alone, or join one
    if (j) madd(nd[j - 1][q], w * j); // NOTE: join one and close
    madd(nd[j + 1][q], w);            // NOTE: open a new team
  }
  dp = nd;
}
ll ans = 0;
for (ll w : dp[0]) madd(ans, w);
```
