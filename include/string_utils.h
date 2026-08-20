#pragma once

#include <string>

namespace qa {

// Small collection of pure string helper functions. Pure functions are
// deliberately included alongside BankAccount to demonstrate testing
// stateless logic vs. stateful objects in the same suite.
namespace string_utils {

std::string trim(const std::string& input);
std::string toUpper(const std::string& input);
bool isPalindrome(const std::string& input);

}  // namespace string_utils
}  // namespace qa
