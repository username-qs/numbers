#include <gmpxx.h>
#include <iostream>
#include <string>

bool isprime(mpz_class n) {
    if (n < 2) return false;
    if (n % 2 == 0) return n == 2;

    mpz_class lim = sqrt(n);
    for (mpz_class i = 3; i * i <= n; i += 2) {
        if (n % i == 0) return false;
    }

    return true;
}

int main(int argc, char* argv[]) {
    
    if (argc != 2) {
        std::cout << "usage: ./trial-division <integer>\n";
        return 1;
    }

    mpz_class N(argv[1]);

    std::cout << N << (isprime(N) ? " is prime\n" : " is not prime\n");
    
    return 0;
}
