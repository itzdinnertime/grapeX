include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.tar.gz
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(compiler_tests
  sanity_test.cpp
  lexer_test.cpp
)
target_link_libraries(compiler_tests PRIVATE compiler_core GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(compiler_tests)
