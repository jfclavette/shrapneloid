target_sources(shrapneloid_core
    PRIVATE
        end_screen.cpp
        game_state_machine.cpp
        gameplay.cpp
        loading_screen.cpp
        main_menu.cpp
        pause_menu.cpp
)

add_subdirectory(ui)
