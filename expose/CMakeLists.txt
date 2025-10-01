cmake_minimum_required(VERSION 3.25)
project(expose_example LANGUAGES CXX VERSION 1.0)

# --------------------------------------------------------------------------------------------------------
# Create executable
# --------------------------------------------------------------------------------------------------------

add_executable(${PROJECT_NAME} "main.cpp")
target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_23)
set_target_properties(${PROJECT_NAME} PROPERTIES CXX_STANDARD 23 CXX_EXTENSIONS OFF CXX_STANDARD_REQUIRED ON)

# --------------------------------------------------------------------------------------------------------
# Link libraries
# --------------------------------------------------------------------------------------------------------
set(SAUCER_DIR "D:/Data/Develop/C++/Saucer/v7.0.0")

target_include_directories(${PROJECT_NAME} PRIVATE ${SAUCER_DIR}/${CMAKE_BUILD_TYPE}/include)
target_link_directories(${PROJECT_NAME} PRIVATE ${SAUCER_DIR}/${CMAKE_BUILD_TYPE}/lib)
target_link_libraries(${PROJECT_NAME} PRIVATE coco.lib saucer.lib)

if (WIN32)
    Set_Target_Properties(${PROJECT_NAME} PROPERTIES
        LINK_FLAGS_RELEASE "/SUBSYSTEM:WINDOWS /ENTRY:mainCRTStartup"
    )
    target_link_libraries(${PROJECT_NAME} PRIVATE gdiplus.lib WindowsApp.lib WinInet.lib shlwapi.lib WebView2LoaderStatic.lib)
endif()

