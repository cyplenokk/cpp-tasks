#include "palindrome.h"

bool IsPalindrome(const std::string& str) {
    auto begin = str.begin();
    auto end = str.end() - 1;

    while (begin < end) {
        while (begin < end && *begin == ' ') {
            begin++;
        }
        while (begin < end && *end == ' ') {
            end--;
        }
        if (*begin != *end) {
            return false;
        }
        begin++;
        end--;
    }

    return true;
}
