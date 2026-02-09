#include "safe_arithmetic.h"
#include <limits>

bool SafeAdd(int64_t a, int64_t b, int64_t& result) {
    if ((a > 0 && b > INT64_MAX - a) || (a < 0 && b < INT64_MIN - a)) {
        return false;
    }
    result = a + b;
    return true;
}

bool SafeSubtract(int64_t a, int64_t b, int64_t& result) {
    if ((b > 0 && a < (INT64_MIN + b)) || (b < 0 && a > (INT64_MAX + b))) {
        return false;
    }
    result = a - b;
    return true;
}

bool SafeMultiply(int64_t a, int64_t b, int64_t& result) {
    if (a == 0 || b == 0) {
        result = 0;
        return true;
    }
    if (a > 0) {
        if (b > 0 && b > INT64_MAX / a) {
            return false;
        } else if (b < 0 && b < INT64_MIN / a) {
            return false;
        }
    } else if (a < 0) {
        if (b > 0 && b > INT64_MIN / a) {
            return false;
        } else if (b < 0 && b < INT64_MAX / a) {
            return false;
        }
    }
    result = a * b;
    return true;
}

bool SafeDivide(int64_t a, int64_t b, int64_t& result) {
    if (b == 0) {
        return false;
    }
    if (a == INT64_MIN && b == -1) {
        return false;
    }
    result = a / b;
    return true;
}
