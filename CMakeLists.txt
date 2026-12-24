cmake_minimum_required(VERSION 3.25)

project(shrapneloid VERSION 0.1)

set(SHRAPNELOID_HUMAN_PROJECT_NAME "Shrapneloid")
configure_file(src/config.h.in config.h)

find_package(raylib CONFIG REQUIRED)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Only for our own code: the headers of dependencies are exempt.
add_library(shrapneloid_warnings INTERFACE)

if(MSVC)
	target_compile_options(shrapneloid_warnings INTERFACE /W4)
else()
	target_compile_options(shrapneloid_warnings
		INTERFACE
			-Wall
			-Wextra
			-Wpedantic
			-Wshadow
			-Wconversion
			-Wsign-conversion
	)
endif()

# Everything but main. Used for both the game and for tests.
add_library(shrapneloid_core STATIC)
add_subdirectory(src/utils)
add_subdirectory(src/engine)
add_subdirectory(src/game)

target_link_libraries(shrapneloid_core
	PUBLIC raylib
	PRIVATE shrapneloid_warnings
)

target_include_directories(shrapneloid_core
	PUBLIC
		"${CMAKE_CURRENT_SOURCE_DIR}/src"
		"${CMAKE_CURRENT_BINARY_DIR}/src"
		"${CMAKE_CURRENT_BINARY_DIR}"
)

add_executable(shrapneloid src/main.cpp)
target_link_libraries(shrapneloid PRIVATE shrapneloid_core shrapneloid_warnings)

set_target_properties(shrapneloid
	PROPERTIES
		DEBUGGER_WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
		VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
)

# Without this, Windows opens a console along with the game. Debug builds keep it
# for the logs.
set_target_properties(shrapneloid PROPERTIES WIN32_EXECUTABLE "$<NOT:$<CONFIG:Debug>>")
if(MSVC)
	# Programs without a console start in WinMain() by default, but ours has main().
	target_link_options(shrapneloid PRIVATE /ENTRY:mainCRTStartup)
endif()

enable_testing()
add_subdirectory(tests)
