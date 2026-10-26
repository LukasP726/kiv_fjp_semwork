#include <fstream>
#include <iostream>
#include <memory>
#include <string>

#include "antlr4-runtime.h"
#include "JazykLexer.h"
#include "JazykParser.h"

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

    parser.program();

    if (errors.errorCount != 0) {
        std::cerr
            << "Program obsahuje "
            << errors.errorCount
            << " syntaktickych chyb.\n";

        return 1;
    }

    std::cout
        << "Syntakticka analyza probehla uspesne: "
        << filename << '\n';

    return 0;
}

