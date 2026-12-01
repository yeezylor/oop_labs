cmake_minimum_required(VERSION 3.14)

project(sound_processor LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(exe_name ${PROJECT_NAME})
set(test_name test)

if(MSVC)
    add_compile_options(/W4 /WX /utf-8)
else()
    add_compile_options(-Wall -Wextra -pedantic -Werror)
endif()

add_library(corelib OBJECT
    wav/wav_reader.cpp
    wav/wav_writer.cpp

    core/wav_source.cpp
    core/sound_processor.cpp

    config/config_parser.cpp

    converters/mute_converter.cpp
    converters/mute_factory.cpp

    converters/mix_converter.cpp
    converters/mix_factory.cpp

    converters/noisegate_converter.cpp
    converters/noisegate_factory.cpp

    converters/factory_manager.cpp
)

target_include_directories(corelib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

add_executable(${exe_name} main.cpp)

target_link_libraries(${exe_name} PRIVATE corelib)
