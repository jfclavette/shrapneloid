find_package(Catch2 3 CONFIG REQUIRED)
include(Catch)

add_executable(shrapneloid_tests
    component_view_tests.cpp
    gameplay_tests.cpp
    world_tests.cpp
)

target_link_libraries(shrapneloid_tests PRIVATE Catch2::Catch2WithMain shrapneloid_core shrapneloid_warnings)

catch_discover_tests(shrapneloid_tests)
