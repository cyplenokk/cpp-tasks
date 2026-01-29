#include "password.h"

const int MIN_ASCII = 33;
const int MAX_ASCII = 126;
const int MIN_LEN = 8;
const int MAX_LEN = 14;

bool ValidatePassword(const std::string& password) {
    int count = 0;
    int upper_letters = 0;
    int lower_letters = 0;
    int numbers = 0;
    int others = 0;
    for (auto it = password.begin(); it != password.end(); ++it) {
        ++count;
        if (not(MIN_ASCII <= static_cast<unsigned char>(*it) && static_cast<unsigned char>(*it) <= MAX_ASCII)) {
            return false;
        } else if (count > MAX_LEN) {
            return false;
        }
        upper_letters += isupper(*it);
        lower_letters += islower(*it);
        numbers += isalnum(*it);
        others += (not(isalnum(*it)) + not(isalpha(*it)));
    }
    if (count < MIN_LEN) {
        return false;
    }
    int types_count = (upper_letters > 0) + (lower_letters > 0) + (numbers > 0) + (others > 0);
    if (types_count <= 3) {
        return false;
    }
    return true;
}
