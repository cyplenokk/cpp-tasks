#include "password.h"

bool ValidatePassword(const std::string& password) {
    int count = 0;
    int upper_letters = 0;
    int lower_letters = 0;
    int numbers = 0;
    int others = 0;
    for (auto it = password.begin(); it != password.end(); ++it) {
        count++;
        if (not(33 <= static_cast<unsigned char>(*it) && static_cast<unsigned char>(*it) <= 126)) {
            return false;
        } 
        else if (count > 14) {
            return false;
        }
        upper_letters += isupper(*it);
        lower_letters += islower(*it);
        numbers += isalnum(*it);
        others += (not(isalnum(*it)) + not(isalpha(*it)));

    }
    if (count < 8) {
        return false;
    }
    int types_count = (upper_letters > 0) + (lower_letters > 0) + (numbers > 0) + (others > 0);
    if (types_count <= 3) {
        return false;
    }

    return true;
}
