#include <iostream>
#include <gmpxx.h>

bool has_square_factor(mpz_class n) {
    if (n%4 == 0) {
        return true;
    } else {
        n >>= mpz_scan1(n.get_mpz_t(), 0);
    }
    
    mpz_class lim = sqrt(n);
    for (mpz_class i = 3; i <= lim; i += 2) {
        if (n % i == 0) {
             n /= i;
             lim = sqrt(n);
             if (n % i == 0) return true;
        }
    } 
    return false;
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "usage: ./trial-division <positive-integer>\n";
        return 1;
    }
    
    mpz_class N(argv[1]);

    std::cout << N
        << (has_square_factor(N) ? " has square factor \n"
                : " does not have square factor\n");

    return 0;
}
