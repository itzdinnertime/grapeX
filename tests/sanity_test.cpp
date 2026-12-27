#include <gtest/gtest.h>

#include "version.h"

// Proves the toolchain, GTest and the compiler_core link all work.
TEST(Sanity, CoreLibraryLinks) { EXPECT_EQ(compiler::version(), "0.1.0"); }
