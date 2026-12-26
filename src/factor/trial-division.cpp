#include <gmp.h>
#include <gmpxx.h>
#include <iostream>
#include <vector>

std::vector<mpz_class> factor(mpz_class n) {
    mp_bitcnt_t v2 = mpz_scan1(n.get_mpz_t(), 0);
    n >>= v2;
    std::vector<mpz_class> result(v2, 2);

    mpz_class lim = sqrt(n);
    for (mpz_class i = 3; i <= lim; i += 2) {
        while (n % i == 0) {
            n /= i;
            result.push_back(i);
            lim = sqrt(n);
        }
    }
    if (n > 1) result.push_back(n);

    return result;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        std::cerr << "usage: ./trial-division <positive-integer>\n";
        return 1;
    }
    mpz_class N(argv[1]);
    
    std::vector<mpz_class> factors = factor(N);
    
    for (const mpz_class& x : factors) {
        std::cout << x << ' ';
    }
    std::cout << '\n';
}
