#ifndef SPIRO_LCM_HPP
#define SPIRO_LCM_HPP

#include <iostream>

unsigned int gcd(unsigned int a, unsigned int b) {
    if (b == 0) {;
        return a;
    }
    return gcd(b, a % b);
}

template <typename M, typename N>
unsigned int lcm(M a, N b) {
    return (a / gcd(a, b)) * b;
}

template <typename M, typename... N>
unsigned int lcm(M a, N... b) {
    return lcm(a, lcm(b...));
}

#endif
