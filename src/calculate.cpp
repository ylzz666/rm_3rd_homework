//
// Created by admin on 2026/3/9.
//
#include <iostream>
#include "calculate.h"

uint64_t MonPow(uint64_t base, uint64_t exp, uint64_t mod) {
    uint64_t result = 1;
    base %= mod;
    while (exp > 0) {
        if (exp & 1) {
            result = ModMul(result, base, mod);
        }
        base = ModMul(base, base, mod);
        exp >>= 1;
    }
    return result;
}

uint64_t ModMul(uint64_t y1, uint64_t y2, uint64_t mod) {
    uint64_t result = 0;
    y1 %= mod;
    while (y2 > 0) {
        if (y2 & 1) {
            result = (result + y1) % mod;
       }
        y1 = (y1 << 1) % mod;
        y2 >>= 1;
    }
    return result;
}
uint64_t GetResult(uint64_t y1, uint64_t y2, uint64_t n, uint64_t p) {
    uint64_t phi = p - 1;
    uint64_t a_mod = n % phi;
    uint64_t b_mod = (p - 2) % phi;
    uint64_t exponent_mod = ModMul(a_mod, b_mod, phi);
    uint64_t y1_pow = MonPow(y1, exponent_mod, p);
    uint64_t x = ModMul(y1_pow, y2, p);
    return x;
}