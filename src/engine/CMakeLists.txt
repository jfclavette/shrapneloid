target_sources(shrapneloid_core
    PRIVATE
        graphics.cpp
        logging.cpp
        music.cpp
        physics.cpp
        platform.cpp
        random.cpp
)

add_subdirectory(components)
add_subdirectory(resources)
