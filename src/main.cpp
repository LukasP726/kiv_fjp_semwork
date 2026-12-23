#include <fstream>
#include <iostream>
#include <memory>
#include <string>

#include "antlr4-runtime.h"
#include "JazykLexer.h"
#include "JazykParser.h"
#include "semantic/SemanticAnalyzer.h"
#include "codegen/CodeGenerator.h"

class ErrorListener final : public antlr4::BaseErrorListener {
public:
    void syntaxError(
        antlr4::Recognizer* /* recognizer */,
        antlr4::Token* /* offendingSymbol */,
        std::size_t line,
        std::size_t charPositionInLine,
        const std::string& message,
        std::exception_ptr /* exception */
    ) override {
        std::cerr
            << "Chyba syntaxe na radku " << line
            << ", sloupec " << charPositionInLine
            << ": " << message << '\n';

        ++errorCount;
    }

    std::size_t errorCount = 0;
};

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr
            << "Pouziti: jazyk <zdrojovy_soubor.jazyk>\n";
        return 2;
    }

    const std::string filename = argv[1];

    std::ifstream inputFile(filename);

    if (!inputFile) {
        std::cerr
            << "Nelze otevrit soubor: "
            << filename << '\n';
        return 2;
    }

    antlr4::ANTLRInputStream input(inputFile);

    JazykLexer lexer(&input);
    antlr4::CommonTokenStream tokens(&lexer);
    JazykParser parser(&tokens);

    ErrorListener errors;

    lexer.removeErrorListeners();
    lexer.addErrorListener(&errors);

    parser.removeErrorListeners();
    parser.addErrorListener(&errors);

    auto* tree = parser.program();

    if (parser.getNumberOfSyntaxErrors() > 0) {
        std::cerr << "Program obsahuje syntaktické chyby.\n";
        return 1;
    }

if (errors.errorCount != 0) {
    std::cerr
        << "Program obsahuje "
        << errors.errorCount
        << " syntaktickych chyb.\n";

    return 1;
}

semantic::SemanticAnalyzer analyzer;
analyzer.analyze(tree);

if (analyzer.hasErrors()) {
    for (const auto& error : analyzer.errors()) {
        std::cerr
            << "Sémantická chyba na řádku "
            << error.line
            << ", sloupci "
            << error.column
            << ": "
            << error.message
            << '\n';
    }

    std::cerr
        << "Program obsahuje "
        << analyzer.errors().size()
        << " sémantických chyb.\n";

    return 1;
}

std::cout
    << "Syntaktická a sémantická analýza proběhla úspěšně: "
    << filename << '\n';

    codegen::CodeGenerator generator(analyzer);
    generator.generate(tree);
    
    std::string outputFilename = filename;
    const std::size_t extensionPosition = outputFilename.rfind(".jazyk");
    
    if (extensionPosition != std::string::npos &&
        extensionPosition == outputFilename.size() - 6) {
        outputFilename.replace(extensionPosition, 6, ".pl0");
    } else {
        outputFilename += ".pl0";
    }
    
    std::ofstream outputFile(outputFilename);
    
    if (!outputFile) {
        std::cerr
            << "Nelze vytvorit vystupni soubor: "
            << outputFilename << '\n';
        return 2;
    }
    
    for (const auto& instruction : generator.instructions()) {
        outputFile << codegen::toString(instruction) << '\n';
    }
    
    if (!outputFile) {
        std::cerr << "Chyba pri zapisu vystupniho souboru.\n";
        return 2;
    }
    
    std::cout
        << "Preklad probehl uspesne: "
        << filename << " -> " << outputFilename << '\n';
    
    return 0;
}

