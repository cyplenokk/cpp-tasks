#include "fp16.h"
#include <cmath>

const uint32_t EXP_MASK_BITS = 0b0111110000000000;
const uint32_t EXP_SHIFT = 10;

const uint32_t MANTISSA_MASK_BITS = 0b0000001111111111;

const uint32_t SIGN_SHIFT = 15;
const uint32_t SIGN_MASK = 0x1;

const float MANTISSA_DIVISOR = 1024.0f;
const int SUBNORMAL_POWER = -14;

const uint32_t EXP_INF_NAN = 31;
const uint32_t ZERO_HEX = 0x0;

const int NORMAL_POWER_SHIFT = 15;

float ConvertFloat16ToFloat(uint16_t float16_bits) {
    uint32_t exponent = ((float16_bits & EXP_MASK_BITS) >> EXP_SHIFT);
    uint32_t mantissa = (float16_bits & MANTISSA_MASK_BITS);
    uint32_t sign = (float16_bits >> SIGN_SHIFT) & SIGN_MASK;

    float answer = 0.0f;

    if (exponent == 0) {
        if (mantissa == 0) {
            answer = 0.0f;
        } else {
            answer = (static_cast<float>(mantissa) / MANTISSA_DIVISOR) * powf(2, SUBNORMAL_POWER);
        }
    } else if (exponent == EXP_INF_NAN) {
        if (mantissa != ZERO_HEX) {
            answer = NAN;
        } else {
            answer = INFINITY;
        }
    } else {
        answer = ldexpf(1.0f + static_cast<float>(mantissa) / MANTISSA_DIVISOR,
                        static_cast<int>(exponent) - NORMAL_POWER_SHIFT);
    }
    if (sign == 1) {
        answer = -answer;
    }
    return answer;
}
