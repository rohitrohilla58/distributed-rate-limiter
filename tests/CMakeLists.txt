include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(googletest)
enable_testing()
set(RATE_LIMITER_SCRIPT_DIR "${CMAKE_SOURCE_DIR}/scripts")
file(GLOB UNIT_TESTS CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/test_*.cpp")
add_executable(unit_tests ${UNIT_TESTS})
target_link_libraries(unit_tests PRIVATE ratelimiter GTest::gtest_main)
include(GoogleTest)
gtest_discover_tests(unit_tests PROPERTIES
  ENVIRONMENT "RATE_LIMITER_SCRIPT_DIR=${RATE_LIMITER_SCRIPT_DIR}")
