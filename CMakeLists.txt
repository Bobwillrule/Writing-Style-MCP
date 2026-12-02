cmake_minimum_required(VERSION 3.21)
project(WritingStyleMCP VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_EXTENSIONS OFF)

add_library(style_core STATIC src/version.cpp)
target_compile_features(style_core PUBLIC cxx_std_20)
target_include_directories(style_core PUBLIC include)
target_compile_definitions(style_core PRIVATE WRITING_STYLE_VERSION="${PROJECT_VERSION}")

find_package(nlohmann_json CONFIG REQUIRED)

include(CTest)
foreach(program IN ITEMS style_cli style_mcp)
    add_executable(${program} src/main.cpp)
    target_link_libraries(${program} PRIVATE style_core)
    target_compile_definitions(${program} PRIVATE WRITING_STYLE_PROGRAM="${program}")

    if(BUILD_TESTING)
        add_test(NAME ${program}.version
            COMMAND "${CMAKE_COMMAND}"
                "-DPROGRAM=$<TARGET_FILE:${program}>"
                "-DEXPECTED=${program} ${PROJECT_VERSION}"
                -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/check_version.cmake")
    endif()
endforeach()

target_link_libraries(style_mcp PRIVATE nlohmann_json::nlohmann_json)
