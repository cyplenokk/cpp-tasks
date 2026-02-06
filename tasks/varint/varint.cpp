#include "varint.h"
#include <iostream>

const uint8_t ONE = 0x7F;
const uint8_t TWO = 0x80;
const int64_t NINE = 9;
const int64_t SEVEN = 7;
const int64_t TEN = 10;

size_t DecodeVarint(const uint8_t* data, size_t size, uint64_t& result) {
    uint64_t answer = 0;
    for (int i = 0; i < size; ++i) {
        uint8_t one_byte = data[i];
        uint64_t seven_bit = one_byte & ONE;  // 0x7F = 0111111
        if ((i == NINE and seven_bit != 1) || (i > TEN)) {
            return 0;
        }
        answer |= seven_bit << (i * SEVEN);
        uint8_t first_bit = one_byte & TWO;
        if (first_bit == 0 and i <= TEN) {
            result = answer;
            return i + 1;
        }
    }
    // result = 0;
    return 0;
}
