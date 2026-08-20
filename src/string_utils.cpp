#include "string_utils.h"

#include <algorithm>
#include <cctype>

namespace qa {
namespace string_utils {

std::string trim(const std::string& input) {
    auto start = std::find_if_not(input.begin(), input.end(), [](unsigned char c) {
        return std::isspace(c);
    });
    auto end = std::find_if_not(input.rbegin(), input.rend(), [](unsigned char c) {
        return std::isspace(c);
    }).base();

    if (start >= end) {
        return "";
    }
    return std::string(start, end);
}

std::string toUpper(const std::string& input) {
    std::string result = input;
    std::transform(result.begin(), result.end(), result.begin(), [](unsigned char c) {
        return std::toupper(c);
    });
    return result;
}

bool isPalindrome(const std::string& input) {
    std::string cleaned;
    for (unsigned char c : input) {
        if (std::isalnum(c)) {
            cleaned += static_cast<char>(std::tolower(c));
        }
    }
    std::string reversed(cleaned.rbegin(), cleaned.rend());
    return cleaned == reversed;
}

}  // namespace string_utils
}  // namespace qa
