#include "./../lib/mod_u64.cpp"
#include <iostream>
#include <string>

bool isprime(u64 n) {
    if (n<2) return false;
    for (u64 p : {2ULL, 3ULL, 5ULL, 7ULL,
            11ULL, 13ULL, 17ULL, 19ULL,
            23ULL, 29ULL, 31ULL, 37ULL}) {
        if (n == p) return true;
        if (n%p == 0) return false;
    }

    u64 d = n-1;
    int s = 0;
    while ((d & 1) == 0) {
        d >>= 1; ++s;
    }

    for (u64 a : {2ULL, 325ULL, 9375ULL,
            28178ULL ,450775ULL, 9780504ULL, 
            1795265022ULL}) {
        if (a%n == 0) continue;
        u64 x = mod_pow(a,d,n);
        if (x == 1 || x == n-1) continue;

        bool composite = true;
        for (int r = 1; r<s; ++r) {
            x = mod_mul(x, x, n);
            if (x == n-1) {
                composite = false;
                break;
            }
        }
        if (composite) return false;
    }
    
    return true;
}

int main(int argc, char* argv[]) {

    if (argc != 2) {
        std::cout << "usage: ./miller-rabin_u64 <uint64-integer>\n";
        return 1;
    }

    u64 N = std::stoull(std::string(argv[1]));

    std::cout << N << (isprime(N) ? " is prime\n" : " is not prime\n");

    return 0;
}
