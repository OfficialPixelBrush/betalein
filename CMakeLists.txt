cmake_minimum_required(VERSION 3.25.0)
cmake_policy(SET CMP0072 NEW)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(Betalein VERSION 0.1.0)

# Try to find Git, but don't fail if it's missing
find_package(Git QUIET)

# TODO: 
if(GIT_FOUND)
    # Get the latest Git commit hash
    execute_process(
        COMMAND ${GIT_EXECUTABLE} rev-parse --short HEAD
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
        OUTPUT_VARIABLE PROJECT_GIT_COMMIT
        OUTPUT_STRIP_TRAILING_WHITESPACE
        ERROR_QUIET
    )

    # Get the current Git branch name
    execute_process(
        COMMAND ${GIT_EXECUTABLE} rev-parse --abbrev-ref HEAD
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
        OUTPUT_VARIABLE PROJECT_GIT_BRANCH
        OUTPUT_STRIP_TRAILING_WHITESPACE
        ERROR_QUIET
    )
else()
    message(WARNING "Git was not found. Version information will not include commit or branch data.")

    set(PROJECT_GIT_COMMIT "unknown")
    set(PROJECT_GIT_BRANCH "unknown")
endif()

# Configure the version header file
configure_file(
    ${CMAKE_SOURCE_DIR}/src/version.h.in
    ${CMAKE_SOURCE_DIR}/src/version.h
)


add_executable(BetrockPlusPlus
    src/main.cpp
)

include_directories(
    "${PROJECT_SOURCE_DIR}/include"
)


target_compile_options(BetrockPlusPlus PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:
        -Wall
        -Wextra
        # Implicit conversions (int32_t -> float, etc.)
        #-Wconversion
        # Sign mismatches
        #-Wsign-conversion
        # Variable shadowing
        #-Wpadded # Warn about padded structs!
        -Wshadow
        # Unused variables, params, etc.
        -Wunused
        -Wuninitialized
        # Treat warnings as errors
        #-Werror
        # Common OOP pitfall
        -Wnon-virtual-dtor
        # C-style casts
        -Wold-style-cast
        # Hides virtual functions
        -Woverloaded-virtual
        # Dereferencing null pointers
        -Wnull-dereference
        # Implicit float -> double conversions
        #-Wdouble-promotion
        # More printf/scanf format checks
        -Wformat=2
        # Warn if struct initialization is missing fields
        #-Wmissing-field-initializers
        # Multiple declarations of the same function/variable
        -Wredundant-decls
        #-Wuseless-cast
        # Comparing floating-point values for equality can be iffy
        #-Wfloat-equal
        # Warn about code that will never be executed (Clang only)
        # TODO: Enable this for the CI builds at some point
        #-fanalyzer
        $<$<CXX_COMPILER_ID:Clang>:-Wunreachable-code>
    >
    $<$<CXX_COMPILER_ID:MSVC>:
        # Enable most warnings / treat warnings as errors
        /W4
        # /WX
        # conversion, possible loss of data
        /w14242
        # conversion, possible loss of data (more cases)
        /w14254
        # member function does not override base
        /w14263
        # unsigned/negative mismatch
        /w14287
        # nonstandard extension used (optional strictness)
        /we4289
        # expression is always false/true
        /w14296
        # expression before comma has no effect
        /w14545
        # function call before comma missing argument
        /w14546
        # operator before comma has no effect
        /w14547
        # operator before comma has no effect
        /w14549
        # expression has no effect
        /w14555
        # pragma warning misuse
        /w14619
        # thread unsafe static init
        /w14640
        # conversion sign mismatch (closest to -Wsign-conversion)
        /w14826
        # wide string literal cast
        /w14905
        # string literal cast
        /w14906
        # illegal copy initialization
        /w14928
        # Strict standards conformance
        /permissive-
        # Suppress "nonstandard extension: nameless struct/union" (no equivalent, extension is intentional)
        /wd4201
        # Implicit conversions (no direct equiv to -Wconversion, C4244 is closest)
        /w14244
        # Sign mismatches (C4245: signed/unsigned mismatch)
        /w14245
        # Variable shadowing (C4456/C4457/C4458/C4459)
        /w14456
        /w14457
        /w14458
        /w14459
        # Unreachable code (C4702)
        /w14702
        # Missing return statement (C4715)
        /w14715
        # Destructor not virtual (C4265)
        /w14265
        # Hides virtual functions (C4264)
        /w14264
        # Uninitialized variables (C4700: uninitialized local variable used)
        /w14700
        # static analysis (catches null deref, uninitialized, etc.)
        # TODO: Enable this for the CI builds at some point
        #/analyze
    >
)


file(GLOB_RECURSE SOURCE_FILES
    "${CMAKE_SOURCE_DIR}/src/*.cpp"
    "${CMAKE_SOURCE_DIR}/src/*.h"
)

set(REQUIRED_STRINGS
    "Copyright \\(c\\)"
    "SPDX-License-Identifier: AGPL-3.0-only"
)

foreach(FILE ${SOURCE_FILES})
    if(FILE MATCHES [[_shader\.h$]])
        continue()
    endif()

    file(READ "${FILE}" CONTENTS)

    foreach(PATTERN ${REQUIRED_STRINGS})
        string(REGEX MATCH "${PATTERN}" MATCH_RESULT "${CONTENTS}")

        if(NOT MATCH_RESULT)
            message(FATAL_ERROR
                "Missing required copyright/SPDX notice in: ${FILE}"
            )
        endif()
    endforeach()
endforeach()

# Detect CPU architecture
if(CMAKE_SYSTEM_PROCESSOR)
    set(ARCH_SUFFIX "${CMAKE_SYSTEM_PROCESSOR}")
else()
    set(ARCH_SUFFIX "unknown")
endif()