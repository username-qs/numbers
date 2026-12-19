#include <cstdint>
#include <iostream>
#include <string>

bool isprime(uint64_t n) {
    if (n < 2) return false;
    if (n % 2 == 0) return n == 2;

    for (uint64_t i = 3; i * i <= n; i += 2) {
        if (n % i == 0) return false;
    }

    return true;
}

int main(int argc, char* argv[]) {
    
    if (argc != 2) {
        std::cout << "usage: ./trial-division <uint64-integer>\n";
        return 1;
    }

    uint64_t N = std::stoull(std::string(argv[1]));

    std::cout << N << (isprime(N) ? " is prime\n" : " is not prime\n");
    
    return 0;
}
