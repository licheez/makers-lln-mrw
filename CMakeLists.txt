
cmake_minimum_required(VERSION 3.20)

option(MAKERS_LLN_NATIVE_TESTS
        "Build native unit tests" OFF)

if(NOT MAKERS_LLN_NATIVE_TESTS)
    find_program(ARDUINO_CLI NAMES arduino-cli REQUIRED)
    include(cmake/arduino-avr.cmake)
endif()

project(MakersLlnMrw LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# MRW header-only library
add_library(makers-lln-mrw INTERFACE)

target_include_directories(makers-lln-mrw INTERFACE
        "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

target_compile_features(makers-lln-mrw INTERFACE
        cxx_std_11
)

if(MAKERS_LLN_NATIVE_TESTS)

    # Unit testing framework
    include(FetchContent)

    FetchContent_Declare(
            googletest
            GIT_REPOSITORY https://github.com/google/googletest.git
            GIT_TAG v1.15.2
    )

    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

    FetchContent_MakeAvailable(googletest)

    enable_testing()

    # Unit test project
    add_subdirectory(tests)

else()

    # Arduino framework
    add_library(arduino-framework INTERFACE)

    target_include_directories(arduino-framework INTERFACE
            "${ARDUINO_CORE}"
            "${ARDUINO_VARIANT}"
    )

    target_compile_definitions(arduino-framework INTERFACE
            ARDUINO=${ARDUINO_VERSION}
            ARDUINO_ARCH_AVR
            ARDUINO_${ARDUINO_BOARD}
            F_CPU=${ARDUINO_F_CPU}
    )

    # BasicExecution sketch
    set(BASIC_EXECUTION_SKETCH
            "${CMAKE_CURRENT_SOURCE_DIR}/examples/BasicExecution/BasicExecution.ino"
    )

    # Treat Arduino sketch as C++ for IDE code analysis
    set_source_files_properties(
            "${BASIC_EXECUTION_SKETCH}"
            PROPERTIES LANGUAGE CXX
    )

    # IDE indexing target
    add_library(BasicExecution-IDE OBJECT EXCLUDE_FROM_ALL
            "${BASIC_EXECUTION_SKETCH}"
    )

    target_link_libraries(BasicExecution-IDE PRIVATE
            makers-lln-mrw
            arduino-framework
    )

    # Actual Arduino compilation
    add_custom_target(BasicExecution
            COMMAND "${ARDUINO_CLI}" compile
            --fqbn "${ARDUINO_FQBN}"
            --library "${CMAKE_CURRENT_SOURCE_DIR}"
            --build-path "${CMAKE_CURRENT_BINARY_DIR}/BasicExecution"
            "${CMAKE_CURRENT_SOURCE_DIR}/examples/BasicExecution"

            COMMENT "Compiling BasicExecution Arduino example"
            USES_TERMINAL
            VERBATIM
    )

endif()
