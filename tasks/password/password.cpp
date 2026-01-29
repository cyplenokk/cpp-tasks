#include "password.h"

const int MIN_ASCII = 33;
const int MAX_ASCII = 126;
const int MIN_LEN = 8;
const int MAX_LEN = 14;

bool ValidatePassword(const std::string& password) {
    int count = 0;
    bool upper_letters = false;
    bool lower_letters = false;
    bool numbers = false;
    bool others = false;
    for (auto it = password.begin(); it != password.end(); ++it) {
        ++count;
        if (not(MIN_ASCII <= static_cast<unsigned char>(*it) && static_cast<unsigned char>(*it) <= MAX_ASCII)) {
            return false;
        } else if (count > MAX_LEN) {
            return false;
        }

        if (isupper(*it)) {
            upper_letters = true;
        } else if (islower(*it)) {
            lower_letters = true;
        } else if (isalnum(*it)) {
            numbers = true;
        } else if (not(isalnum(*it)) + not(isalpha(*it))) {
            others = true;
        }
    }
    if (count < MIN_LEN) {
        return false;
    }
    int types_count = upper_letters + lower_letters + numbers + others;
    if (types_count < 3) {
        return false;
    }
    return true;
}
