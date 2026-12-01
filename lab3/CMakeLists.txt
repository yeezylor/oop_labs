cmake_minimum_required(VERSION 3.14)
project(goalkeeper LANGUAGES CXX)

set(game_sources
    main.cpp
    core/game.cpp
    objects/keeper.cpp
    objects/striker.cpp
    objects/ball.cpp
    terminal/terminal.cpp
    terminal/scoreboard.cpp
)

add_executable(goalkeeper ${game_sources})

# В локализованной сборке MSVC Ninja может пропустить заголовки из /showIncludes.
if(MSVC AND CMAKE_GENERATOR MATCHES "Ninja")
    set(game_headers
        core/field.h core/game.h
        objects/game_object.h objects/keeper.h objects/striker.h objects/ball.h
        terminal/terminal.h terminal/scoreboard.h
    )
    list(TRANSFORM game_headers PREPEND "${CMAKE_CURRENT_SOURCE_DIR}/")
    set_source_files_properties(${game_sources} PROPERTIES OBJECT_DEPENDS "${game_headers}")
endif()

target_compile_features(goalkeeper PRIVATE cxx_std_17)
target_include_directories(goalkeeper PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

if(MSVC)
    target_compile_options(goalkeeper PRIVATE /W4 /WX /utf-8)
else()
    target_compile_options(goalkeeper PRIVATE -Wall -Wextra -pedantic -Werror)
endif()
