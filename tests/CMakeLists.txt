# Use an installed GoogleTest if available, otherwise fetch a pinned release.
find_package(GTest 1.14 CONFIG QUIET)
if(NOT GTest_FOUND)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
    # Use the same CRT as the rest of the project on MSVC.
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)
endif()

add_executable(agv_tests
    test_grid.cpp
    test_astar.cpp
    test_render.cpp)
target_link_libraries(agv_tests PRIVATE agv::core GTest::gtest_main)
agv_set_warnings(agv_tests)
agv_enable_sanitizers(agv_tests)

include(GoogleTest)
gtest_discover_tests(agv_tests)

# End-to-end smoke test of the command line tool.
add_test(NAME cli_warehouse_map
         COMMAND agv_plan ${PROJECT_SOURCE_DIR}/maps/warehouse.txt)
set_tests_properties(cli_warehouse_map PROPERTIES PASS_REGULAR_EXPRESSION "path length: [0-9]+ steps")
