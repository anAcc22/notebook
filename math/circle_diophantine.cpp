#include "../templates/base_template.hpp"

pair<ll, ll> find_soln(ll n) {
    if (n == 0ll)
        return {0ll, 0ll};
    vector<ll> factors = factor(n);
    static mt19937 rng(42ll);
    ll are = 1ll, aim = 0ll;
    bool contrib = false;
    for (ll i = 0ll; i < (ll)factors.size(); i++) {
        ll p = factors[i];
        if (i == 0ll || (factors[i] != factors[i - 1ll]))
            contrib = false;
        else
            contrib = !contrib;
        if ((p & 3ll) == 3ll) {
            if (contrib) {
                are *= p;
                aim *= p;
            }
            continue;
        }
        ll z = 0;
        while (true) {
            ll a = rng() % (p - 3ll) + 2;
            z = modpow(a, (p - 1ll) >> 2ll, p);
            if (modmul(z, z, p) == p - 1)
                break;
        }
        ll np = p;
        while ((__int128)z * (__int128)z >= (__int128)p) {
            np %= z;
            swap(np, z);
        }
        ll vsqr = p - z * z;
        ll v = vsqr;
        if (vsqr > 1ll) {
            while (true) {
                ll nval = (v + vsqr / v) >> 1ll;
                if (nval >= v) {
                    v = nval;
                    break;
                }
                v = nval;
            }
        }
        tie(are, aim) = pair<ll, ll>(are * z - aim * v, are * v + aim * z);
    }
    return {abs(are), abs(aim)};
}