cmake_minimum_required(VERSION 3.21)
project(SaucerDemo LANGUAGES CXX VERSION 1.0.0)

set(NO_CONSOLE ON CACHE BOOL "Disable console window on Windows")

# --------------------------------------------------------------------------------------------------------
# Create executable
# --------------------------------------------------------------------------------------------------------

add_executable(${PROJECT_NAME})
target_sources(${PROJECT_NAME} PRIVATE "src/main.cpp")

target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_23)
set_target_properties(${PROJECT_NAME} PROPERTIES CXX_STANDARD 23 CXX_EXTENSIONS OFF CXX_STANDARD_REQUIRED ON)

if (NO_CONSOLE AND WIN32)   # no console window for release build
    set_target_properties(${PROJECT_NAME} PROPERTIES
        LINK_FLAGS_RELEASE "/SUBSYSTEM:WINDOWS /ENTRY:mainCRTStartup"
    )
endif()
# --------------------------------------------------------------------------------------------------------
# Link libraries
# --------------------------------------------------------------------------------------------------------
set(SAUCER_DIR "D:/Data/Develop/C++/Saucer/v7.0.0")

# Debug Options
if (CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_definitions(${PROJECT_NAME} PRIVATE DEBUG)
    if (MSVC)
        # target_compile_options(${PROJECT_NAME} PRIVATE /W4 /WX)
        target_compile_options(${PROJECT_NAME} PRIVATE /permissive- /Zc:__cplusplus /bigobj /Od)
    else()
        target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -Wpedantic -Werror -g -O0)
    endif()
endif()

# Release Options
if (CMAKE_BUILD_TYPE STREQUAL "Release")
    target_compile_definitions(${PROJECT_NAME} PRIVATE NDEBUG
        SAUCER_NO_LOGGING
        SAUCER_NO_ASSERTS
    )
    if (MSVC)
        target_compile_options(${PROJECT_NAME} PRIVATE /O2 /Oi /Ot /GL /Gy /Zc:__cplusplus /bigobj)
        set_target_properties(${PROJECT_NAME} PROPERTIES LINK_FLAGS "/LTCG")
    else()
        target_compile_options(${PROJECT_NAME} PRIVATE -O3)
    endif()
endif()

target_include_directories(${PROJECT_NAME} PRIVATE ${SAUCER_DIR}/${CMAKE_BUILD_TYPE}/include)
target_link_directories(${PROJECT_NAME} PRIVATE ${SAUCER_DIR}/${CMAKE_BUILD_TYPE}/lib)
target_link_libraries(${PROJECT_NAME} PRIVATE coco.lib saucer.lib)

# --------------------------------------------------------------------------------------------------------
# Remove console window on Windows
if (WIN32)
    target_link_libraries(${PROJECT_NAME} PRIVATE gdiplus.lib WindowsApp.lib WinInet.lib shlwapi.lib WebView2LoaderStatic.lib)
endif()

# --------------------------------------------------------------------------------------------------------
# Copy HTML file to build directory
file(COPY ${PROJECT_SOURCE_DIR}/web DESTINATION ${CMAKE_BINARY_DIR}/${CMAKE_BUILD_TYPE})

add_subdirectory("expose")