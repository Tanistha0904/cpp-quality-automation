#include "string_utils.h"

#include <gtest/gtest.h>

using namespace qa::string_utils;

// ---------- trim ----------

TEST(StringUtilsTrim, RemovesLeadingAndTrailingSpaces) {
    EXPECT_EQ(trim("   hello world   "), "hello world");
}

TEST(StringUtilsTrim, ReturnsEmptyStringForAllWhitespace) {
    EXPECT_EQ(trim("     "), "");
}

TEST(StringUtilsTrim, ReturnsEmptyStringForEmptyInput) {
    EXPECT_EQ(trim(""), "");
}

TEST(StringUtilsTrim, LeavesInternalSpacesUntouched) {
    EXPECT_EQ(trim("  a  b  c  "), "a  b  c");
}

// ---------- toUpper ----------

TEST(StringUtilsToUpper, ConvertsLowercaseToUppercase) {
    EXPECT_EQ(toUpper("hello"), "HELLO");
}

TEST(StringUtilsToUpper, LeavesAlreadyUppercaseUnchanged) {
    EXPECT_EQ(toUpper("HELLO"), "HELLO");
}

TEST(StringUtilsToUpper, HandlesMixedCaseAndDigits) {
    EXPECT_EQ(toUpper("Hello123"), "HELLO123");
}

TEST(StringUtilsToUpper, HandlesEmptyString) {
    EXPECT_EQ(toUpper(""), "");
}

// ---------- isPalindrome ----------

TEST(StringUtilsIsPalindrome, RecognizesSimplePalindrome) {
    EXPECT_TRUE(isPalindrome("racecar"));
}

TEST(StringUtilsIsPalindrome, RejectsNonPalindrome) {
    EXPECT_FALSE(isPalindrome("hello"));
}

TEST(StringUtilsIsPalindrome, IgnoresCaseAndPunctuation) {
    EXPECT_TRUE(isPalindrome("A man, a plan, a canal: Panama"));
}

TEST(StringUtilsIsPalindrome, EmptyStringIsPalindrome) {
    EXPECT_TRUE(isPalindrome(""));
}

TEST(StringUtilsIsPalindrome, SingleCharacterIsPalindrome) {
    EXPECT_TRUE(isPalindrome("x"));
}
