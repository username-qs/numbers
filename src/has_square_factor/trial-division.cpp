#include <bit>
#include <cstdint>
#include <iostream>
#include <string>
bool has_square_factor(uint64_t n) {
    if (n%4 == 0) {
        return true;
    } else {
        n >>= std::countr_zero(n);
    }
    
   for (uint64_t i = 3; i <= n/i; i += 2) {
       if (n % i == 0) {
            n /= i;
            if (n % i == 0) return true;
       }
   } 
    return false;
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cout << "usage: ./*/trial-division <uint64-integer>\n";
        return 1;
    }
    
    uint64_t N = std::stoull(std::string(argv[1]));

    std::cout << N << (has_square_factor(N) ? " has square factor\n" : " doesn't have square factor\n");

    return 0;
}
