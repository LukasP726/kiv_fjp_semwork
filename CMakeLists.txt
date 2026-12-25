cmake_minimum_required(VERSION 3.20)

project(Jazyk LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(ANTLR4_RUNTIME_DIR
    "${CMAKE_CURRENT_SOURCE_DIR}/../antlr4/runtime/Cpp"
    CACHE PATH "Path to the ANTLR4 C++ runtime directory"
)

set(ANTLR4_INCLUDE_DIR
    "${ANTLR4_RUNTIME_DIR}/runtime/src"
)

set(ANTLR4_LIBRARY
    "${ANTLR4_RUNTIME_DIR}/build/runtime/libantlr4-runtime.a"
)

if(NOT EXISTS "${ANTLR4_INCLUDE_DIR}/antlr4-runtime.h")
    message(FATAL_ERROR
        "ANTLR4 headers not found: ${ANTLR4_INCLUDE_DIR}"
    )
endif()

if(NOT EXISTS "${ANTLR4_LIBRARY}")
    message(FATAL_ERROR
        "ANTLR4 library not found: ${ANTLR4_LIBRARY}"
    )
endif()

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

find_package(Threads REQUIRED)

# --------------------------------------------------
# Main compiler executable
# --------------------------------------------------

add_executable(jazyk
    src/main.cpp
    src/semantic/SymbolTable.cpp
    src/semantic/SemanticAnalyzer.cpp
    src/semantic/ConstantExpressionEvaluator.cpp
    src/codegen/Instruction.cpp
    src/codegen/CodeGenerator.cpp
    src/ir/IRGenerator.cpp
    src/ir/IRValidator.cpp
    src/ir/IRLowering.cpp
    src/ir/IRLoweringContext.cpp
    src/ir/IRReadIntegerLowering.cpp
    src/backend/PL0Backend.cpp
    ${ANTLR_GENERATED_SOURCES}
)

target_include_directories(jazyk PRIVATE
    "${ANTLR4_INCLUDE_DIR}"
    "${GENERATED_DIR}"
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/semantic"
)

target_link_libraries(jazyk PRIVATE
    "${ANTLR4_LIBRARY}"
    Threads::Threads
    uuid
)

# --------------------------------------------------
# Compiler warnings
# --------------------------------------------------

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(jazyk PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )
endif()

# --------------------------------------------------
# Tests
# --------------------------------------------------

include(CTest)

if(BUILD_TESTING)

    # Symbol table tests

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

    # Semantic analyzer tests

    add_executable(test_semantic_analyzer
        tests/test_semantic_analyzer.cpp
        src/semantic/SymbolTable.cpp
        src/semantic/SemanticAnalyzer.cpp
        src/semantic/ConstantExpressionEvaluator.cpp
        ${ANTLR_GENERATED_SOURCES}
    )

    target_include_directories(test_semantic_analyzer PRIVATE
        "${ANTLR4_INCLUDE_DIR}"
        "${GENERATED_DIR}"
        "${CMAKE_CURRENT_SOURCE_DIR}/src"
        "${CMAKE_CURRENT_SOURCE_DIR}/src/semantic"
    )

    target_link_libraries(test_semantic_analyzer PRIVATE
        "${ANTLR4_LIBRARY}"
        Threads::Threads
        uuid
    )

    add_test(
        NAME semantic_analyzer
        COMMAND test_semantic_analyzer
    )

    add_executable(test_constant_expression_evaluator
    tests/test_constant_expression_evaluator.cpp
    src/semantic/SymbolTable.cpp
    src/semantic/ConstantExpressionEvaluator.cpp
    ${ANTLR_GENERATED_SOURCES}
    )

    target_include_directories(test_constant_expression_evaluator PRIVATE
        src
        generated/jazyk/grammar
        ${ANTLR4_INCLUDE_DIRS}
        ${ANTLR4_RUNTIME_DIR}/runtime/src
    )

    target_link_libraries(test_constant_expression_evaluator PRIVATE
        ${ANTLR4_LIBRARY}
    )

    add_test(
        NAME constant_expression_evaluator
        COMMAND test_constant_expression_evaluator
    )

        # Code generator tests

    add_executable(test_codegen
        tests/test_codegen.cpp
        src/semantic/SymbolTable.cpp
        src/semantic/SemanticAnalyzer.cpp
        src/semantic/ConstantExpressionEvaluator.cpp
        src/codegen/Instruction.cpp
        src/codegen/CodeGenerator.cpp
        ${ANTLR_GENERATED_SOURCES}
    )

    target_include_directories(test_codegen PRIVATE
        "${ANTLR4_INCLUDE_DIR}"
        "${GENERATED_DIR}"
        "${CMAKE_CURRENT_SOURCE_DIR}/src"
        "${CMAKE_CURRENT_SOURCE_DIR}/src/semantic"
    )

    target_link_libraries(test_codegen PRIVATE
        "${ANTLR4_LIBRARY}"
        Threads::Threads
        uuid
    )

    add_test(
        NAME codegen
        COMMAND test_codegen
    )


        # IR generator tests

    add_executable(test_ir_generator
        tests/test_ir_generator.cpp
        src/semantic/SymbolTable.cpp
        src/semantic/SemanticAnalyzer.cpp
        src/semantic/ConstantExpressionEvaluator.cpp
        src/ir/IRGenerator.cpp
        src/ir/IRValidator.cpp
        ${ANTLR_GENERATED_SOURCES}
    )

    target_include_directories(test_ir_generator PRIVATE
        "${ANTLR4_INCLUDE_DIR}"
        "${GENERATED_DIR}"
        "${CMAKE_CURRENT_SOURCE_DIR}/src"
        "${CMAKE_CURRENT_SOURCE_DIR}/src/semantic"
    )

    target_link_libraries(test_ir_generator PRIVATE
        "${ANTLR4_LIBRARY}"
        Threads::Threads
        uuid
    )

    add_test(
        NAME ir_generator
        COMMAND test_ir_generator
    )

        # IR validator tests

    add_executable(test_ir_validator
        tests/test_ir_validator.cpp
        src/ir/IRValidator.cpp
    )

    target_include_directories(test_ir_validator PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/src"
    )

    add_test(
        NAME ir_validator
        COMMAND test_ir_validator
    )

        # IR lowering tests

    add_executable(test_ir_lowering
        tests/test_ir_lowering.cpp
        src/ir/IRLowering.cpp
        src/ir/IRLoweringContext.cpp
        src/ir/IRReadIntegerLowering.cpp
        src/ir/IRValidator.cpp
    )

    target_include_directories(test_ir_lowering PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/src"
    )

    add_test(
        NAME ir_lowering
        COMMAND test_ir_lowering
    )


    # PL/0 backend tests

    add_executable(test_pl0_backend
        tests/test_pl0_backend.cpp
        src/backend/PL0Backend.cpp
        src/codegen/Instruction.cpp
        src/ir/IRValidator.cpp
    )

    target_include_directories(test_pl0_backend PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/src"
    )

    add_test(
        NAME pl0_backend
        COMMAND test_pl0_backend
    )


endif()

message(STATUS "ANTLR4 runtime: ${ANTLR4_RUNTIME_DIR}")
message(STATUS "ANTLR4 library: ${ANTLR4_LIBRARY}")
