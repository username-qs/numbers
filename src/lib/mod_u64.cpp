#include <cstdint>

using u64 = uint64_t;
using u128 = __uint128_t;

// a*b % mod
u64 mod_mul(u64 a, u64 b, u64 mod) {
    return static_cast<u64>(static_cast<u128>(a) * b % mod);
}

// a^b % mod
u64 mod_pow(u64 a, u64 b, u64 mod) {
    u64 result = 1;
    a %= mod;
    while (b > 0) {
        if (b&1) result = mod_mul(result, a, mod);
        a = mod_mul(a, a, mod);
        b >>= 1;
    }
    return result;
}
