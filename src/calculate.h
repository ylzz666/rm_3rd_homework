//
// Created by admin on 2026/3/9.
//
#ifndef COMMUNICATION_CALCULATE_H
#define COMMUNICATION_CALCULATE_H
#include <iostream>

uint64_t MonPow(uint64_t base, uint64_t exp, uint64_t mod);
uint64_t ModMul(uint64_t y1, uint64_t y2, uint64_t mod);
uint64_t GetResult(uint64_t y1, uint64_t y2, uint64_t n, uint64_t p);

#endif // COMMUNICATION_CALCULATE_H