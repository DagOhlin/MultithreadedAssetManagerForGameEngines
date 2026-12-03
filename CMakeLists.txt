cmake_minimum_required(VERSION 3.14 FATAL_ERROR)
set(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH} "${CMAKE_SOURCE_DIR}/cmake")
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(NAME AssetManager)
project(${NAME})

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

include(FetchContent)

# --- Get zlib if don't have it
find_package(ZLIB QUIET)

if(NOT ZLIB_FOUND AND NOT EXISTS "${CMAKE_BINARY_DIR}/_deps/zlib-src/")
    message(STATUS "fetching zlib...")
    set(ZLIB_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

    set(FETCHCONTENT_UPDATE_DISCONNECTED ON)

    FetchContent_Declare(
        zlib
        GIT_REPOSITORY https://github.com/madler/zlib
        GIT_TAG        v1.3.1
    )

    FetchContent_MakeAvailable(zlib)

    if(NOT TARGET ZLIB::ZLIB)
        add_library(ZLIB::ZLIB ALIAS zlibstatic)
    endif()

    # Stub FindZLIB so libzip's find_package(ZLIB) succeeds against the fetched target
    file(MAKE_DIRECTORY "${CMAKE_BINARY_DIR}/fake_modules")
    file(WRITE "${CMAKE_BINARY_DIR}/fake_modules/FindZLIB.cmake" [=[
set(ZLIB_FOUND TRUE)
set(ZLIB_VERSION_STRING "1.3.1")
set(ZLIB_VERSION "1.3.1")
set(ZLIB_LIBRARIES ZLIB::ZLIB)
set(ZLIB_INCLUDE_DIRS "")
]=])
    list(PREPEND CMAKE_MODULE_PATH "${CMAKE_BINARY_DIR}/fake_modules")
endif()


# --- Get libzip
set(BUILD_TOOLS OFF CACHE BOOL "" FORCE)
set(BUILD_REGRESS OFF CACHE BOOL "" FORCE)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_DOC OFF CACHE BOOL "" FORCE)
set(LIBZIP_DO_INSTALL OFF CACHE BOOL "" FORCE)

set(FETCHCONTENT_UPDATE_DISCONNECTED ON)

FetchContent_Declare(
    libzip
    GIT_REPOSITORY https://github.com/nih-at/libzip/
    GIT_TAG        v1.12.1
)

# fix compile problem for gcc
if(WIN32 AND CMAKE_C_COMPILER_ID STREQUAL "GNU")
    add_compile_definitions(DWORD_MAX=0xFFFFFFFFUL)
endif()

FetchContent_MakeAvailable(libzip)

# add files
file(GLOB_RECURSE PROJECT_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_LIST_DIR}/sources/*.cpp")
set(PROJECT_INCLUDE "${CMAKE_CURRENT_LIST_DIR}/sources/" "${CMAKE_CURRENT_LIST_DIR}/headers/")

add_executable(${NAME})
target_sources(${PROJECT_NAME} PRIVATE ${PROJECT_SOURCES})
target_include_directories(${PROJECT_NAME} PRIVATE ${PROJECT_INCLUDE})

target_compile_definitions(${PROJECT_NAME} PRIVATE
    UNICODE
    _UNICODE
    NOMINMAX
    WIN32_LEAN_AND_MEAN
    PACKAGE_DIR="${CMAKE_CURRENT_LIST_DIR}/packages/" # adds PACKAGE_DIR as cpp constant
)

target_link_libraries(${PROJECT_NAME} PRIVATE libzip::zip ZLIB::ZLIB)
