include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(version1 version1_test.cxx)
target_link_libraries(version1 GTest::gtest_main guid)

add_executable(version3 version3_test.cxx)
target_link_libraries(version3 GTest::gtest_main guid)

add_executable(md5_test md5_test.cxx)
target_link_libraries(md5_test GTest::gtest_main guid)

include(GoogleTest)
gtest_discover_tests(version1)
gtest_discover_tests(version3)
gtest_discover_tests(md5_test)
