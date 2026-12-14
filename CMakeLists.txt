cmake_minimum_required(VERSION 3.14 FATAL_ERROR)
set(CMAKE_POLICY_VERSION_MINIMUM 3.18...3.27) # Makes sndfile happy

set(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH} "${CMAKE_SOURCE_DIR}/cmake")
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(ENABLE_IMGUI_DEMO "Include ImGui demo source" ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

set(NAME AssetManager)
project(${NAME})

message(STATUS "==== If you're building for the first time, it may take several minutes. ====")

include(FetchContent)

set(FETCHCONTENT_UPDATES_DISCONNECTED ON CACHE BOOL "" FORCE)
set(BUILD_TESTING OFF CACHE BOOL "" FORCE)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_TOOLS OFF CACHE BOOL "" FORCE)
set(FETCHCONTENT_QUIET OFF)


# --- Get OpenAL
set(LIBTYPE STATIC CACHE STRING "" FORCE)
set(ALSOFT_UTILS OFF CACHE BOOL "" FORCE)
set(ALSOFT_EXAMPLES OFF CACHE BOOL "" FORCE)
set(ALSOFT_TESTS OFF CACHE BOOL "" FORCE)
set(ALSOFT_INSTALL OFF CACHE BOOL "" FORCE)
set(ALSOFT_NO_CONFIG_UTIL ON CACHE BOOL "" FORCE)

FetchContent_Declare(
  OpenAL
  GIT_REPOSITORY https://github.com/kcat/openal-soft
  GIT_TAG 1.23.1
  GIT_SHALLOW TRUE
  EXCLUDE_FROM_ALL
)
FetchContent_MakeAvailable(OpenAL)


# --- Get zlib if don't have it (needed for libzip)
find_package(ZLIB QUIET)

if(NOT ZLIB_FOUND)
    message(STATUS "fetching zlib...")
    set(ZLIB_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

    FetchContent_Declare(
        zlib
        GIT_REPOSITORY https://github.com/madler/zlib
        GIT_TAG        v1.3.1
        GIT_SHALLOW TRUE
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
set(BUILD_REGRESS OFF CACHE BOOL "" FORCE)
set(BUILD_DOC OFF CACHE BOOL "" FORCE)
set(LIBZIP_DO_INSTALL OFF CACHE BOOL "" FORCE)
set(ENABLE_BZIP2 OFF CACHE BOOL "" FORCE)
set(ENABLE_LZMA OFF CACHE BOOL "" FORCE)
set(ENABLE_ZSTD OFF CACHE BOOL "" FORCE)
set(ENABLE_OPENSSL OFF CACHE BOOL "" FORCE)
set(ENABLE_GNUTLS OFF CACHE BOOL "" FORCE)
set(ENABLE_MBEDTLS OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    libzip
    GIT_REPOSITORY https://github.com/nih-at/libzip/
    GIT_TAG        v1.12.1
    GIT_SHALLOW TRUE
    EXCLUDE_FROM_ALL
)

# fix compile problem for gcc
if(WIN32 AND CMAKE_C_COMPILER_ID STREQUAL "GNU")
    add_compile_definitions(DWORD_MAX=0xFFFFFFFFUL)
endif()

FetchContent_MakeAvailable(libzip)

# --- Get DirectX toolkit
set(BUILD_XAUDIO_WIN10 OFF CACHE BOOL "" FORCE)
set(BUILD_XAUDIO_WIN8 OFF CACHE BOOL "" FORCE)
set(BUILD_XAUDIO_REDIST OFF CACHE BOOL "" FORCE)
set(BUILD_SAMPLE OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
  DirectXTK
  GIT_REPOSITORY https://github.com/microsoft/DirectXTK.git
  GIT_TAG oct2025
  GIT_SHALLOW TRUE
  EXCLUDE_FROM_ALL
)
FetchContent_MakeAvailable(DirectXTK)

# --- Get sndfile
set(BUILD_PROGRAMS OFF CACHE BOOL "" FORCE)
set(ENABLE_CPACK OFF CACHE BOOL "" FORCE)
set(ENABLE_PACKAGE_CONFIG OFF CACHE BOOL "" FORCE)
set(INSTALL_PKGCONFIG_MODULE OFF CACHE BOOL "" FORCE)
set(INSTALL_MANPAGES OFF CACHE BOOL "" FORCE)
set(ENABLE_EXTERNAL_LIBS OFF CACHE BOOL "" FORCE)
set(ENABLE_MPEG OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
  sndfile
  GIT_REPOSITORY https://github.com/libsndfile/libsndfile.git
  GIT_TAG 1.2.2
  GIT_SHALLOW TRUE
  EXCLUDE_FROM_ALL
)
FetchContent_MakeAvailable(sndfile)

# --- Get imgui
FetchContent_Declare(
  imgui
  GIT_REPOSITORY https://github.com/ocornut/imgui.git
  GIT_TAG v1.93.1
  GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(imgui)

# # actually nuild imgui as a static library
add_library(imgui STATIC
    ${imgui_SOURCE_DIR}/imgui.cpp
    ${imgui_SOURCE_DIR}/imgui_draw.cpp
    ${imgui_SOURCE_DIR}/imgui_tables.cpp
    ${imgui_SOURCE_DIR}/imgui_widgets.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_sdl3.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_dx11.cpp)

if(ENABLE_IMGUI_DEMO)
    target_sources(imgui PRIVATE ${imgui_SOURCE_DIR}/imgui_demo.cpp)
endif()

target_include_directories(imgui PUBLIC ${imgui_SOURCE_DIR} ${imgui_SOURCE_DIR}/backends)
target_link_libraries(imgui PUBLIC SDL3::SDL3 d3d11)

# --- Get SDL if needed
find_package(SDL3 CONFIG)

if(NOT SDL3_FOUND)
    message(STATUS "SDL3 not found, fetching")

    set(SDL_SHARED OFF CACHE BOOL "" FORCE)
    set(SDL_STATIC ON CACHE BOOL "" FORCE)
    set(SDL_TESTS OFF CACHE BOOL "" FORCE)
    set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
    set(SDL_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(SDL_INSTALL OFF CACHE BOOL "" FORCE)

    FetchContent_Declare(
        SDL3
        GIT_REPOSITORY https://github.com/libsdl-org/SDL
        GIT_TAG release-3.4.8
        GIT_SHALLOW TRUE
        EXCLUDE_FROM_ALL
    )
    FetchContent_MakeAvailable(SDL3)
endif()

# --- Get fastgltf
set(FASTGLTF_BUILD_TESTS OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
  fastgltf
  GIT_REPOSITORY https://github.com/spnda/fastgltf/
  GIT_TAG v0.9.0
  GIT_SHALLOW TRUE
  EXCLUDE_FROM_ALL
)
FetchContent_MakeAvailable(fastgltf)


# add files
file(GLOB_RECURSE PROJECT_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_LIST_DIR}/sources/*.cpp")
set(PROJECT_INCLUDE "${CMAKE_CURRENT_LIST_DIR}/sources/" "${CMAKE_CURRENT_LIST_DIR}/headers/" "${CMAKE_CURRENT_LIST_DIR}/external/")

add_executable(${NAME})
target_sources(${PROJECT_NAME} PRIVATE ${PROJECT_SOURCES})
target_include_directories(${PROJECT_NAME} PRIVATE ${PROJECT_INCLUDE})

target_compile_definitions(${PROJECT_NAME} PRIVATE
    UNICODE
    _UNICODE
    NOMINMAX
    WIN32_LEAN_AND_MEAN
    PACKAGE_DIR="${CMAKE_CURRENT_LIST_DIR}/packages/" # adds PACKAGE_DIR as cpp constant
    EXE_DIR=$<IF:$<CONFIG:DEBUG>,"${CMAKE_CURRENT_LIST_DIR}/build/Debug/","${CMAKE_CURRENT_LIST_DIR}/build/Release/">
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    libzip::zip
    ZLIB::ZLIB
    d3d11
    DirectXTK
    OpenAL::OpenAL
    sndfile
    SDL3::SDL3
    imgui
    fastgltf
)

# compile shaders
set(SHADER_PATH "${CMAKE_CURRENT_LIST_DIR}/shaders")
set(VS_SHADER "${SHADER_PATH}/vs.hlsl")
set(PS_SHADER "${SHADER_PATH}/ps.hlsl")
set(HLSL_SHADER_FILES ${VS_SHADER} ${PS_SHADER})

set_source_files_properties(${VS_SHADER} PROPERTIES ShaderType "vs")
set_source_files_properties(${PS_SHADER} PROPERTIES ShaderType "ps")
set_source_files_properties(${HLSL_SHADER_FILES} PROPERTIES ShaderModel "5_0")

set(SHADER_OUTPUT_DIR "${CMAKE_BINARY_DIR}/shaders")
file(MAKE_DIRECTORY "${SHADER_OUTPUT_DIR}")

foreach(FILE ${HLSL_SHADER_FILES})
    get_filename_component(FILE_WE ${FILE} NAME_WE)
    set(CSO_FILE "${SHADER_OUTPUT_DIR}/${FILE_WE}.cso")
    set(PDB_FILE "${SHADER_OUTPUT_DIR}/${FILE_WE}.pdb") # it doesn't build without this
    list(APPEND CSO_SHADER_FILES ${CSO_FILE})

    get_source_file_property(shadertype ${FILE} ShaderType)
    get_source_file_property(shadermodel ${FILE} ShaderModel)

    add_custom_command(
        OUTPUT ${CSO_FILE} ${PDB_FILE}
        COMMAND fxc.exe /nologo /Emain /T${shadertype}_${shadermodel} $<IF:$<CONFIG:DEBUG>,/Od,/O1> /Zi
                /Fo ${CSO_FILE} /Fd ${PDB_FILE} ${FILE}
        DEPENDS ${FILE}
        COMMENT "HLSL ${FILE}"
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
        VERBATIM
    )
endforeach()

add_custom_target(Shaders DEPENDS ${CSO_SHADER_FILES})
add_dependencies(${PROJECT_NAME} Shaders)

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
COMMAND ${CMAKE_COMMAND} -E copy_if_different ${CSO_SHADER_FILES} $<TARGET_FILE_DIR:${PROJECT_NAME}>
COMMAND_EXPAND_LISTS)
