# ==============================================================================
# CrowdFlow Simulation Engine - CMake build
#
# Targets:
#   crowdflow_core    Static library with the reusable engine implementation.
#   crowdflow_engine  Command-line executable (application entry point).
#   crowdflow_tests   GoogleTest executable, registered with CTest
#                     (only when BUILD_TESTING is ON).
# ==============================================================================

# 3.25 is the oldest CMake providing every feature used below
# (notably FetchContent_Declare(... SYSTEM)). See docs/development.md.
cmake_minimum_required(VERSION 3.25)

# Single source of truth for the engine version.
project(CrowdFlowEngine
    VERSION 0.0.1
    DESCRIPTION "CrowdFlow crowd simulation engine"
    LANGUAGES CXX
)

# --- Reject in-source builds --------------------------------------------------
if(PROJECT_SOURCE_DIR STREQUAL PROJECT_BINARY_DIR)
    message(FATAL_ERROR
        "In-source builds are not supported. Use a separate build directory, e.g.:\n"
        "  cmake -S engine -B build/engine")
endif()

# --- Default build type for single-config generators (Makefiles, Ninja) -------
get_property(crowdflow_is_multi_config GLOBAL PROPERTY GENERATOR_IS_MULTI_CONFIG)
if(NOT crowdflow_is_multi_config AND NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type (Debug or Release)" FORCE)
    message(STATUS "CMAKE_BUILD_TYPE not specified; defaulting to Debug")
endif()

# --- Language standard --------------------------------------------------------
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# --- Compiler warnings (applied only to CrowdFlow's own targets) --------------
function(crowdflow_enable_warnings target)
    target_compile_options(${target} PRIVATE
        "$<$<CXX_COMPILER_ID:MSVC>:/W4;/permissive->"
        "$<$<CXX_COMPILER_ID:GNU,Clang,AppleClang>:-Wall;-Wextra;-Wpedantic>"
    )
endfunction()

# --- crowdflow_core: reusable engine library ----------------------------------
add_library(crowdflow_core STATIC
    src/core/Engine.cpp
)
target_include_directories(crowdflow_core
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include
)
target_compile_features(crowdflow_core PUBLIC cxx_std_20)
target_compile_definitions(crowdflow_core
    PRIVATE
        CROWDFLOW_VERSION="${PROJECT_VERSION}"
)
crowdflow_enable_warnings(crowdflow_core)

# --- crowdflow_engine: command-line executable --------------------------------
add_executable(crowdflow_engine
    src/main.cpp
)
target_link_libraries(crowdflow_engine PRIVATE crowdflow_core)
crowdflow_enable_warnings(crowdflow_engine)

# --- Tests --------------------------------------------------------------------
# include(CTest) defines the standard BUILD_TESTING option (default ON)
# and calls enable_testing().
include(CTest)

if(BUILD_TESTING)
    include(FetchContent)

    # GoogleTest v1.17.0 official release asset, pinned by SHA-256.
    # SYSTEM marks its headers as system headers so our warning flags
    # do not report issues inside third-party code.
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/releases/download/v1.17.0/googletest-1.17.0.tar.gz
        URL_HASH SHA256=65fab701d9829d38cb77c14acdc431d2108bfdbf8979e40eb8ae567edf10b27c
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
        SYSTEM
    )

    # MSVC: build GoogleTest against the same (DLL) C runtime as our targets
    # to avoid LNK2038 RuntimeLibrary mismatches. Ignored by other compilers.
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
    set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)

    FetchContent_MakeAvailable(googletest)

    add_executable(crowdflow_tests
        tests/EngineTest.cpp
    )
    target_link_libraries(crowdflow_tests
        PRIVATE
            crowdflow_core
            GTest::gtest_main
    )
    # Expected version for tests, derived from the same project() version.
    target_compile_definitions(crowdflow_tests
        PRIVATE
            CROWDFLOW_EXPECTED_VERSION="${PROJECT_VERSION}"
    )
    crowdflow_enable_warnings(crowdflow_tests)

    include(GoogleTest)
    gtest_discover_tests(crowdflow_tests)
endif()
