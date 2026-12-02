#include "../templates/proton_template.hpp"

void or_transform(vector<ll>& P, bool inverse, ll md) {
    ll n = P.size();
    for (ll len = 1; 2 * len <= n; len <<= 1ll) {
        for (ll i = 0; i < n; i += (2ll * len)) {
            for (ll j = 0; j < len; j++) {
                ll u = P[i + j];
                ll v = P[i + len + j];
                if (!inverse) {
                    P[i + len + j] = (v + u >= md ? v + u - md : v + u);
                } else {
                    P[i + len + j] = (v - u < 0 ? v - u + md : v - u);
                }
            }
        }
    }
}

vector<ll> disjoint_conv(const vector<ll>& ia, const vector<ll>& ib, ll maxdeg, ll md) {
    ll sz = 1ll << maxdeg;
    
    // Flattened 2D tables: hat_A[popcount][mask]
    vector<vector<ll>> hat_A(maxdeg + 1, vector<ll>(sz, 0ll));
    vector<vector<ll>> hat_B(maxdeg + 1, vector<ll>(sz, 0ll));
    vector<vector<ll>> hat_C(maxdeg + 1, vector<ll>(sz, 0ll));

    // 1. Initialize tables using popcounts
    for (ll i = 0ll; i < sz; i++) {
        ll pc = __builtin_popcountll(i);
        hat_A[pc][i] = ia[i];
        hat_B[pc][i] = ib[i];
    }

    // 2. Forward OR transform along each popcount layer
    for (ll d = 0ll; d <= maxdeg; d++) {
        or_transform(hat_A[d], false, md);
        or_transform(hat_B[d], false, md);
    }

    // 3. Pointwise polynomial multiplication (O(n^2 * 2^n))
    for (ll mask = 0ll; mask < sz; mask++) {
        for (ll i = 0ll; i <= maxdeg; i++) {
            for (ll j = 0ll; i + j <= maxdeg; j++) {
                hat_C[i + j][mask] = (hat_C[i + j][mask] + hat_A[i][mask] * hat_B[j][mask]) % md;
            }
        }
    }

    // 4. Inverse OR transform along each popcount layer
    for (ll d = 0ll; d <= maxdeg; d++) {
        or_transform(hat_C[d], true, md);
    }

    // 5. Gather and reconstruct result
    vector<ll> oc(sz, 0ll);
    for (ll i = 0ll; i < sz; i++) {
        oc[i] = hat_C[__builtin_popcountll(i)][i];
    }

    return oc;
}