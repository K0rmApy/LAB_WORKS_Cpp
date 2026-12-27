#include <iostream>
#include "BitArray.h"

int main()
{
    BitArray a(8, 12);
    BitArray b(8, 10);

    std::cout << "a      = " << a.to_string() << '\n';
    std::cout << "b      = " << b.to_string() << '\n';
    std::cout << "a & b  = " << (a & b).to_string() << '\n';
    std::cout << "a | b  = " << (a | b).to_string() << '\n';
    std::cout << "a ^ b  = " << (a ^ b).to_string() << '\n';
    std::cout << "~a     = " << (~a).to_string() << '\n';
    std::cout << "a << 2 = " << (a << 2).to_string() << '\n';

    a.push_back(true);
    std::cout << "size = " << a.size() << ", count = " << a.count() << '\n';

    return 0;
}
