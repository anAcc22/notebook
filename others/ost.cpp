#include "../templates/base_template.hpp"
#include <ext/pb_ds/assoc_container.hpp>

// NOTE: find_by_order(k) -> iterator to k-th smallest (0-indexed)
//       order_of_key(x)  -> number of keys strictly less than x
using Ost = __gnu_pbds::tree<
    ll, __gnu_pbds::null_type, less<>, __gnu_pbds::rb_tree_tag,
    __gnu_pbds::tree_order_statistics_node_update>;
