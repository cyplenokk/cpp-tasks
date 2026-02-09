#include "bitops.h"

const int BITS_IN_BYTE = 8;
const int BITS_IN_UINT64 = 64;

const int SHIFT_0 = 56;
const int SHIFT_1 = 40;
const int SHIFT_2 = 24;
const int SHIFT_3 = 8;
const int SHIFT_4 = 8;
const int SHIFT_5 = 24;
const int SHIFT_6 = 40;
const int SHIFT_7 = 56;

const uint64_t MASK_BYTE_0 = 0x00000000000000FFULL;
const uint64_t MASK_BYTE_1 = 0x000000000000FF00ULL;
const uint64_t MASK_BYTE_2 = 0x0000000000FF0000ULL;
const uint64_t MASK_BYTE_3 = 0x00000000FF000000ULL;
const uint64_t MASK_BYTE_4 = 0x000000FF00000000ULL;
const uint64_t MASK_BYTE_5 = 0x0000FF0000000000ULL;
const uint64_t MASK_BYTE_6 = 0x00FF000000000000ULL;
const uint64_t MASK_BYTE_7 = 0xFF00000000000000ULL;

const int BIT_7 = 7;

const int SHIFT_8 = 8;
const int SHIFT_16 = 16;
const int SHIFT_32 = 32;

const uint8_t NUMBER = 0xFF;

uint64_t SwapBytes(uint64_t value) {
    uint64_t first = (value & MASK_BYTE_0) << SHIFT_0;
    uint64_t second = (value & MASK_BYTE_1) << SHIFT_1;
    uint64_t third = (value & MASK_BYTE_2) << SHIFT_2;
    uint64_t fourth = (value & MASK_BYTE_3) << SHIFT_3;
    uint64_t fifth = (value & MASK_BYTE_4) >> SHIFT_4;
    uint64_t sixth = (value & MASK_BYTE_5) >> SHIFT_5;
    uint64_t seventh = (value & MASK_BYTE_6) >> SHIFT_6;
    uint64_t eighth = (value & MASK_BYTE_7) >> SHIFT_7;
    return first | second | third | fourth | fifth | sixth | seventh | eighth;
}

uint64_t ReverseBits(uint64_t value) {
    uint64_t answer = 0;
    if (value == 0ULL || value == UINT64_MAX) {
        return value;
    }
    for (int j = 0; j < BITS_IN_UINT64; ++j) {
        answer |= ((value >> j) & 1ULL) << (BITS_IN_UINT64 - 1 - j);
    }
    return answer;
}

uint64_t ReverseBitsInBytes(uint64_t value) {
    uint64_t answer = 0ULL;
    for (int i = 0; i < BITS_IN_UINT64 / BITS_IN_BYTE; ++i) {
        uint8_t byte = (value >> (i * BITS_IN_BYTE)) & NUMBER;
        uint8_t rev_bits = 0;

        for (int j = 0; j < BITS_IN_BYTE; ++j) {
            rev_bits |= ((byte >> j) & 1) << (BIT_7 - j);
        }

        answer |= static_cast<uint64_t>(rev_bits) << (i * BITS_IN_BYTE);
    }
    return answer;
}

uint64_t SetBits(uint64_t value, uint64_t offset, uint64_t count, uint64_t bits) {
    uint64_t mask = 0ULL;
    if (count == BITS_IN_UINT64) {
        mask = ~0ULL;
    } else {
        mask = ((1ULL << count) - 1ULL) << offset;
    }
    uint64_t new_bits = bits << offset;
    value = (value & ~mask) | (new_bits & mask);
    return value;
}

uint64_t ExtractBits(uint64_t value, uint64_t offset, uint64_t count) {
    if (count == BITS_IN_UINT64) {
        return value;
    } else {
        uint64_t mask = ((1ULL << count) - 1ULL) << offset;
        value = (value & mask) >> offset;
    }
    return value;
}

uint32_t CountSetBits(uint64_t value) {
    uint32_t count = 0;
    for (int i = 0; i < BITS_IN_UINT64; ++i) {
        uint64_t new_bit = (value & (1ULL << i)) >> i;
        if (new_bit == 1ULL) {
            count += 1;
        }
    }
    return count;
}

uint32_t CountTrailingZeros(uint64_t value) {
    if (value == 0) {
        return BITS_IN_UINT64;
    }
    for (uint32_t i = 0; i < BITS_IN_UINT64; ++i) {
        uint64_t new_bit = (value & (1ULL << i)) >> i;
        if (new_bit == 1ULL) {
            return i;
        }
    }
    return BITS_IN_UINT64;
}

uint32_t CountLeadingZeros(uint64_t value) {
    uint32_t count = 0;
    if (value == 0ULL) {
        return BITS_IN_UINT64;
    }
    for (int i = BITS_IN_UINT64 - 1; i >= 0; --i) {
        uint64_t new_bit = (value & (1ULL << i)) >> i;
        if (new_bit != 0ULL) {
            return count;
        } else {
            count += 1;
        }
    }
    return BITS_IN_UINT64;
}

uint64_t RotateLeft(uint64_t value, uint32_t shift) {
    shift = shift % BITS_IN_UINT64;
    if (shift == 0) {
        return value;
    }
    uint64_t left = value << shift;
    uint64_t right = value >> (BITS_IN_UINT64 - shift);
    return right | left;
}

uint64_t RotateRight(uint64_t value, uint32_t shift) {
    shift = shift % BITS_IN_UINT64;
    if (shift == 0) {
        return value;
    }
    uint64_t left = value << (BITS_IN_UINT64 - shift);
    uint64_t right = value >> shift;
    return right | left;
}

bool IsPowerOfTwo(uint64_t value) {
    if (value != 0) {
        return (value & (value - 1)) == 0;
    }
    return false;
}

uint64_t RoundUpToPowerOfTwo(uint64_t value) {
    if (value == 0) {
        return 1ULL;
    }
    value -= 1ULL;
    value |= value >> 1;
    value |= value >> 2;
    value |= value >> 4;
    value |= value >> SHIFT_8;
    value |= value >> SHIFT_16;
    value |= value >> SHIFT_32;
    value += 1;
    return value;
}

uint64_t AlignDown(uint64_t value, uint64_t alignment) {
    return value & ~(alignment - 1);
}

uint64_t AlignUp(uint64_t value, uint64_t alignment) {
    return (value + alignment - 1) & ~(alignment - 1);
}