### Project General CMake File ###

###############################################################################

### CMake General Configuration ###

cmake_minimum_required(VERSION 3.29)

###############################################################################

### Project Configuration ###

# Project Name
set(PROJECT_NAME imguiapp)
project(${PROJECT_NAME} LANGUAGES ASM C CXX)

# Project Directory Paths
set(DIR_ASSETS "${CMAKE_SOURCE_DIR}/deps/assets")
set(DIR_BIN "${CMAKE_SOURCE_DIR}/bin")
set(DIR_BUILD "${CMAKE_SOURCE_DIR}/build")
set(DIR_DOC "${CMAKE_SOURCE_DIR}/doc")
set(DIR_INC "${CMAKE_SOURCE_DIR}/include")
set(DIR_SRC "${CMAKE_SOURCE_DIR}/src")
set(DIR_LIB "${CMAKE_SOURCE_DIR}/lib")
set(DIR_TOOL "${CMAKE_SOURCE_DIR}/tool")
set(DIR_CMAKE_TOOLCHAIN "${CMAKE_SOURCE_DIR}/toolchain")

###############################################################################

### Build Options ###

# Target Build Platform OS
set(TARGET_PLATFORM "Linux" CACHE STRING "Target Build: Linux/Windows/Mingw")
set_property(CACHE TARGET_PLATFORM PROPERTY STRINGS Linux Windows Mingw)

# Dear Imgui Backend to use
set(IMGUI_BACKEND "SDL" CACHE STRING "Backend for Dear ImGui")
set_property(CACHE IMGUI_BACKEND PROPERTY STRINGS "SDL" "GLFW")

# Build with static/dynamic library linkage
option(BUILD_STATIC
    "Link statically instead of dynamically (SDL unsupported)" OFF
)

# Build the UI frontend and the application executable
option(BUILD_UI
    "Build the UI frontend and the application (needs graphics libraries)" ON
)

# Build the core unit tests
option(BUILD_TESTS "Build the core unit tests" ON)

###############################################################################

### Check For Required Tools ###

# Mandatory required tools (only needed by the UI frontend)
if(BUILD_UI)
    find_package(OpenGL REQUIRED)
    if(TARGET_PLATFORM STREQUAL "Linux")
        find_package(X11 REQUIRED)
    endif()
endif()

###############################################################################

### Build Setup ###

# Project C Version to use
set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# Project C++ Version to use
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Software Version
set(VERSION_X 1)
set(VERSION_Y 0)
set(VERSION_Z 0)

# Build Development Version
if(CMAKE_BUILD_TYPE MATCHES Debug)
    set(VERSION_DEV true)
else()
    set(VERSION_DEV false)
endif()

# Set Version String
set(VERSION v_${VERSION_X}_${VERSION_Y}_${VERSION_Z})
set(VERSION_SUFFIX "")
if(VERSION_DEV)
    set(VERSION_SUFFIX "_dev")
    set(VERSION ${VERSION}${VERSION_SUFFIX})
endif()

# Set Project build output binary name
set(PROJECT_OUT ${PROJECT_NAME}_${VERSION})

# Set build output directory
set(DIR_OUT_BIN ${DIR_BIN})
if(TARGET_PLATFORM STREQUAL "Linux")
    set(DIR_OUT_BIN ${DIR_OUT_BIN}/linux)
elseif(TARGET_PLATFORM STREQUAL "Mingw" OR TARGET_PLATFORM STREQUAL "Windows")
    set(DIR_OUT_BIN ${DIR_OUT_BIN}/windows)
else()
    message(STATUS FATAL_ERROR "Undefined Target Platform")
endif()
if(CMAKE_BUILD_TYPE MATCHES Debug)
    set(DIR_OUT_BIN ${DIR_OUT_BIN}/debug)
else()
    set(DIR_OUT_BIN ${DIR_OUT_BIN}/release)
endif()
if(IMGUI_BACKEND STREQUAL "SDL")
    set(DIR_OUT_BIN ${DIR_OUT_BIN}/sdl)
elseif(IMGUI_BACKEND STREQUAL "GLFW")
    set(DIR_OUT_BIN ${DIR_OUT_BIN}/glfw)
endif()
if(BUILD_STATIC)
    set(DIR_OUT_BIN ${DIR_OUT_BIN}_static)
endif()
set(DIR_OUT_BIN ${DIR_OUT_BIN}/${PROJECT_OUT})

###############################################################################

### Compile Definitions (Global Defines -DFLAG=X) ###

set(COMPILE_DEFS)

# Debug Version
if(CMAKE_BUILD_TYPE MATCHES Debug)
    list(APPEND COMPILE_DEFS DEBUG=1)
endif()

# Imgui Backend
if(IMGUI_BACKEND STREQUAL "SDL")
    list(APPEND COMPILE_DEFS IMGUI_BACKEND_SDL=1)
elseif(IMGUI_BACKEND STREQUAL "GLFW")
    list(APPEND COMPILE_DEFS IMGUI_BACKEND_GLFW=1)
endif()

# Common Build
#list(APPEND COMPILE_DEFS
#    #FLAG=1
#    # ...
#)

###############################################################################

### Show Build Configuration ###

# Header
message(STATUS "---------------------------------------")
message(STATUS "Project:         ${PROJECT_NAME}")
message(STATUS "Target Platform: ${TARGET_PLATFORM}")

# Build Type
if(CMAKE_BUILD_TYPE MATCHES Debug)
    message(STATUS "Build Type:      Debug")
elseif(CMAKE_BUILD_TYPE MATCHES Release)
    message(STATUS "Build Type:      Release")
else()
    message(STATUS "Build Type:      Unkwown")
endif()

# Build Version
message(STATUS "Version:         ${VERSION}")

# Imgui Backend
if(NOT BUILD_UI)
    message(STATUS "UI:              Disabled (core only)")
elseif(IMGUI_BACKEND STREQUAL "SDL")
    message(STATUS "ImGui Backend: SDL2 + OpenGL3")
elseif(IMGUI_BACKEND STREQUAL "GLFW")
    message(STATUS "Imgui Backend: GLFW + OpenGL3")
else()
    message(STATUS FATAL_ERROR "Imgui Backend: Undefined")
endif()

message(STATUS "C Standard:      ${CMAKE_C_STANDARD}")
message(STATUS "C++ Standard:    ${CMAKE_CXX_STANDARD}")

# Show Compile Definitions
message(STATUS "Compile definitions:")
foreach(def ${COMPILE_DEFS})
    message(STATUS "    ${def}")
endforeach()

# Footer
message(STATUS "---------------------------------------")

###############################################################################

### Project Library Dependencies ###

# Run CMakeDeps to get/update project dependencies (libraries, tools, etc)
include(CMakeDeps.cmake)

###############################################################################

### Fonts Assets Build ###

if(BUILD_UI)
    include(build_fonts.cmake)
endif()

###############################################################################

### Core and UI Components ###

# Components used by every build, with or without a UI
add_subdirectory(src/project_info)
add_subdirectory(src/core)

# UI frontend (Dear ImGui) and the official Dear ImGui demo
if(BUILD_UI)
    add_subdirectory(src/ui/imgui)
    add_subdirectory(src/ui/imgui_demo)
endif()

# Core unit tests (no UI dependencies)
if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(test)
endif()

###############################################################################

### Build Target ###

if(NOT BUILD_UI)
    return()
endif()

# Sources files
set(SRC_FILES
    ${DIR_SRC}/main.cpp
)

# Build executable binary
add_executable(${PROJECT_NAME} ${SRC_FILES})

# Add Compile Definitions
target_compile_definitions(${PROJECT_NAME} PRIVATE ${COMPILE_DEFS})

# Add headers directories
target_include_directories(${PROJECT_NAME} PUBLIC ${DIR_INC})

# Libraries for linkage (-lLIBRARY)
target_link_libraries(${PROJECT_NAME}
    core
    ui_imgui
    imgui_demo
)
if(TARGET_PLATFORM STREQUAL "Mingw" OR TARGET_PLATFORM STREQUAL "Windows")
    target_link_libraries(${PROJECT_NAME}
        version
    )
endif()

# Set Compiler Flags
target_compile_options(${PROJECT_NAME} PRIVATE
    $<$<COMPILE_LANGUAGE:C>:${C_FLAGS}>
    $<$<COMPILE_LANGUAGE:CXX>:${CXX_FLAGS}>
)

# Set Linker Flags
target_link_options(${PROJECT_NAME} PRIVATE ${LINK_FLAGS})

# Set build target properties
set_target_properties(${PROJECT_NAME}
    PROPERTIES
    C_STANDARD ${CMAKE_C_STANDARD}
    CXX_STANDARD ${CMAKE_CXX_STANDARD}
    CXX_EXTENSIONS OFF
    OUTPUT_NAME ${PROJECT_OUT}
)

###############################################################################

### Pre-Build Targets ###

# Write CMake variables into C/C++ code project version information file
configure_file(
    ${DIR_SRC}/project_info/project_info.h.in
    ${DIR_SRC}/project_info/project_info.h
    @ONLY
)

# Touch project_info.cpp to force update __DATE__ and __TIME__ and rebuild it
add_custom_target(update_version
    ${CMAKE_COMMAND} -E touch ${DIR_SRC}/project_info/project_info.cpp
)

# Setup the Pre-Build Targets as dependencies to run before the Build
add_dependencies(${PROJECT_NAME}
    update_version
    # ...
)

###############################################################################

### Post-Build Targets ###

# Copy executable and assets to debug/ and bin/ directory
set(DIR_DEBUG "${DIR_BUILD}/debug")
if(TARGET_PLATFORM STREQUAL "Linux")
    set(DIR_DEBUG "${DIR_BUILD}/debug/linux")
elseif(TARGET_PLATFORM STREQUAL "Windows")
    set(DIR_DEBUG "${DIR_BUILD}/debug/windows")
elseif(TARGET_PLATFORM STREQUAL "Mingw")
    set(DIR_DEBUG "${DIR_BUILD}/debug/mingw")
endif()
add_custom_command(
    TARGET ${PROJECT_NAME}
    POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory "${DIR_DEBUG}"
    COMMAND ${CMAKE_COMMAND} -E make_directory "${DIR_OUT_BIN}"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "$<TARGET_FILE:${PROJECT_NAME}>"
        "${DIR_DEBUG}/${PROJECT_NAME}"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "$<TARGET_FILE:${PROJECT_NAME}>"
        "${DIR_OUT_BIN}/"
    COMMAND ${CMAKE_COMMAND} -E make_directory "${DIR_ASSETS}"
    COMMAND ${CMAKE_COMMAND} -E copy_directory "${DIR_ASSETS}" "${DIR_DEBUG}/"
    COMMAND ${CMAKE_COMMAND} -E copy_directory "${DIR_ASSETS}" "${DIR_OUT_BIN}/"
    COMMENT "Copying output binary and assets to debug/ and bin/ directories"
)

# Add Windows DLL libraries to output directory
if(NOT BUILD_STATIC)
    if(TARGET_PLATFORM STREQUAL "Mingw" OR TARGET_PLATFORM STREQUAL "Windows")
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "$<TARGET_RUNTIME_DLLS:${PROJECT_NAME}>" "${DIR_OUT_BIN}/"
            COMMAND_EXPAND_LISTS
            COMMENT "Copying project runtime DLLs libs to output directory"
        )
    endif()
    if(TARGET_PLATFORM STREQUAL "Mingw")
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${LIBGCC_DLL}" "${DIR_OUT_BIN}/"
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${LIBSTDCPP_DLL}" "${DIR_OUT_BIN}/"
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${LIBPTHREAD_DLL}" "${DIR_OUT_BIN}/"
            COMMENT "Copying MinGW runtime DLLs libs to output directory"
        )
    endif()
endif()

###############################################################################
