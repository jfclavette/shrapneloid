target_sources(shrapneloid_core
    PRIVATE
        actions.cpp
)

add_subdirectory(systems/gameplay)
add_subdirectory(resources)
add_subdirectory(states)
