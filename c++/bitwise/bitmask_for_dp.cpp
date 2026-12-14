#include <iostream>
#include <bitset>
using namespace std;



int main() {
    u_int32_t mask = 0;

    // 1. set bit 0 and bit 2 -> 0101 (5 in decimal)
    mask |= (1U << 0);
    mask |= (1U << 2);

    cout << "after setting bits 0 and 2: "<< mask << "(" << bitset<4>(mask)<< ")\n";

    // 2. check is bit 2 is set
    bool is_bit2_on = ((mask>>2) & 1U) != 0;
    std::cout << "Is bit 2 ON? " << (is_bit2_on ? "yes" : "no") << "\n";


    // 3. unset bit 0
    mask &= ~(1U << 0);
    std::cout << "After unsetting bit 0:     " << mask
              << " (" << std::bitset<4>(mask) << ")\n";

    // 4. TOGGLE bit 1 (OFF -> ON) -> 0110 in binary (6 in decimal)
    mask ^= (1U << 1);
    std::cout << "After toggling bit 1:      " << mask
              << " (" << std::bitset<4>(mask) << ")\n";

    // 5. TOGGLE bit 2 (ON -> OFF) -> 0010 in binary (2 in decimal)
    mask ^= (1U << 2);
    std::cout << "After toggling bit 2:      " << mask
              << " (" << std::bitset<4>(mask) << ")\n";

    int n = 4;
    u_int32_t full_mask = (1U << n) - 1; // 00001111 in binary (15 in decimal)
    return 0;
}