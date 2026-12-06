#include "../templates/base_template.hpp"

// PERF: https://codeforces.com/blog/entry/62393
// NOTE: unordered_map<ll, int, custom_hash> mp;
struct custom_hash {
  static ul splitmix64(ul x) {
    x += 0x9e3779b97f4a7c15;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
    x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
    return x ^ (x >> 31);
  }
  size_t operator()(ul x) const {
    static const ul FIXED_RANDOM = gen();
    return splitmix64(x + FIXED_RANDOM);
  }
};
