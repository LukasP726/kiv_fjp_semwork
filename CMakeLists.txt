
cmake_minimum_required(VERSION 3.20)

project(Jazyk LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Cesta k sestavenému ANTLR4 C++ runtime.
# Lze ji předat při konfiguraci pomocí:
# -DANTLR4_RUNTIME_DIR=/cesta/k/antlr4/runtime/Cpp
set(ANTLR4_RUNTIME_DIR
    "${CMAKE_CURRENT_SOURCE_DIR}/../antlr4/runtime/Cpp"
    CACHE PATH "Path to the ANTLR4 C++ runtime source/build directory"
)

set(ANTLR4_INCLUDE_DIR
    "${ANTLR4_RUNTIME_DIR}/runtime/src"
)

set(ANTLR4_LIBRARY
    "${ANTLR4_RUNTIME_DIR}/build/runtime/libantlr4-runtime.a"
)

# Ověření externí závislosti.
if(NOT EXISTS "${ANTLR4_INCLUDE_DIR}/antlr4-runtime.h")
    message(FATAL_ERROR
        "ANTLR4 headers not found: ${ANTLR4_INCLUDE_DIR}\n"
        "Set ANTLR4_RUNTIME_DIR to the ANTLR4 C++ runtime directory."
    )
endif()

if(NOT EXISTS "${ANTLR4_LIBRARY}")
    message(FATAL_ERROR
        "ANTLR4 static library not found: ${ANTLR4_LIBRARY}\n"
        "Build the ANTLR4 C++ runtime before building this project."
    )
endif()

# ANTLR generované zdrojové soubory.
set(GENERATED_DIR
    "${CMAKE_CURRENT_SOURCE_DIR}/generated/jazyk/grammar"
)

set(ANTLR_GENERATED_SOURCES
    "${GENERATED_DIR}/JazykLexer.cpp"
    "${GENERATED_DIR}/JazykParser.cpp"
    "${GENERATED_DIR}/JazykVisitor.cpp"
    "${GENERATED_DIR}/JazykBaseVisitor.cpp"
)

foreach(source_file IN LISTS ANTLR_GENERATED_SOURCES)
    if(NOT EXISTS "${source_file}")
        message(FATAL_ERROR
            "Generated ANTLR source not found: ${source_file}\n"
            "Run scripts/generate-parser.sh first."cmake_minimum_required(VERSION 3.20)

project(Jazyk LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Cesta k sestavenému ANTLR4 C++ runtime.
# Lze ji předat při konfiguraci pomocí:
# -DANTLR4_RUNTIME_DIR=/cesta/k/antlr4/runtime/Cpp
set(ANTLR4_RUNTIME_DIR
    "${CMAKE_CURRENT_SOURCE_DIR}/../antlr4/runtime/Cpp"
    CACHE PATH "Path to the ANTLR4 C++ runtime source/build directory"
)

set(ANTLR4_INCLUDE_DIR
    "${ANTLR4_RUNTIME_DIR}/runtime/src"
)

set(ANTLR4_LIBRARY
    "${ANTLR4_RUNTIME_DIR}/build/runtime/libantlr4-runtime.a"
)

# Ověření externí závislosti.
if(NOT EXISTS "${ANTLR4_INCLUDE_DIR}/antlr4-runtime.h")
    message(FATAL_ERROR
        "ANTLR4 headers not found: ${ANTLR4_INCLUDE_DIR}\n"
        "Set ANTLR4_RUNTIME_DIR to the ANTLR4 C++ runtime directory."
    )
endif()

if(NOT EXISTS "${ANTLR4_LIBRARY}")
    message(FATAL_ERROR
        "ANTLR4 static library not found: ${ANTLR4_LIBRARY}\n"
        "Build the ANTLR4 C++ runtime before building this project."
    )
endif()

# ANTLR generované zdrojové soubory.
set(GENERATED_DIR
    "${CMAKE_CURRENT_SOURCE_DIR}/generated/jazyk/grammar"
)

set(ANTLR_GENERATED_SOURCES
    "${GENERATED_DIR}/JazykLexer.cpp"
    "${GENERATED_DIR}/JazykParser.cpp"
    "${GENERATED_DIR}/JazykVisitor.cpp"
    "${GENERATED_DIR}/JazykBaseVisitor.cpp"
)

foreach(source_file IN LISTS ANTLR_GENERATED_SOURCES)
    if(NOT EXISTS "${source_file}")
        message(FATAL_ERROR
            "Generated ANTLR source not found: ${source_file}\n"
            "Run scripts/generate-parser.sh first."
        )
    endif()
endforeach()

add_executable(jazyk
    src/main.cpp
    ${ANTLR_GENERATED_SOURCES}
)

target_include_directories(jazyk PRIVATE
    "${ANTLR4_INCLUDE_DIR}"
    "${GENERATED_DIR}"
)

find_package(Threads REQUIRED)

target_link_libraries(jazyk PRIVATE
    "${ANTLR4_LIBRARY}"
    Threads::Threads
    uuid
)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(jazyk PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )
endif()

message(STATUS "ANTLR4 runtime: ${ANTLR4_RUNTIME_DIR}")
message(STATUS "ANTLR4 library: ${ANTLR4_LIBRARY}")
        )
    endif()
endforeach()

add_executable(jazyk
    src/main.cpp
    src/semantic/SymbolTable.cpp
    src/semantic/SemanticAnalyzer.cpp
    ${ANTLR_GENERATED_SOURCES}
)

target_include_directories(jazyk PRIVATE
    "${ANTLR4_INCLUDE_DIR}"
    "${GENERATED_DIR}"
)

find_package(Threads REQUIRED)

target_link_libraries(jazyk PRIVATE
    "${ANTLR4_LIBRARY}"
    Threads::Threads
    uuid
)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(jazyk PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )
endif()

message(STATUS "ANTLR4 runtime: ${ANTLR4_RUNTIME_DIR}")
message(STATUS "ANTLR4 library: ${ANTLR4_LIBRARY}")

include(CTest)

if(BUILD_TESTING)
    add_executable(test_symbol_table
        tests/test_symbol_table.cpp
        src/semantic/SymbolTable.cpp
    )

    target_include_directories(test_symbol_table PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/src/semantic"
    )

    add_test(
        NAME symbol_table
        COMMAND test_symbol_table
    )
endif()
