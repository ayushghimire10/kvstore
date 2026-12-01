#include <gtest/gtest.h>
#include "kv/version.hpp"

TEST(Version, IsNotEmpty) { EXPECT_FALSE(kv::version().empty()); }
TEST(Version, MatchesExpected) { EXPECT_EQ(kv::version(), "0.1.0"); }