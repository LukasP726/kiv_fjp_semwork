
// Generated from jazyk/grammar/Jazyk.g4 by ANTLR 4.13.2

#pragma once


#include "antlr4-runtime.h"




class  JazykLexer : public antlr4::Lexer {
public:
  enum {
    PROCEDURA = 1, ZAVOLEJ = 2, CELOCISSELNA = 3, LOGICKA = 4, PROMENNA = 5, 
    KONSTANTA = 6, POKUD = 7, PAK = 8, JINAK = 9, DOKUD = 10, DELEJ = 11, 
    KONEC = 12, PRECTI = 13, VYPIS = 14, PRAVDA = 15, NEPRAVDA = 16, JE_VETSI_NEBO_ROVNO = 17, 
    JE_MENSI_NEBO_ROVNO = 18, JE_VETSI_NEZ = 19, JE_MENSI_NEZ = 20, JE_ROVNO = 21, 
    NENI_ROVNO = 22, PLUS = 23, MINUS = 24, KRAT = 25, DELENO = 26, NEBO = 27, 
    NE = 28, A = 29, JE = 30, LPAREN = 31, RPAREN = 32, SEMICOLON = 33, 
    INTEGER = 34, IDENTIFIER = 35, COMMENT = 36, NEWLINE = 37, WS = 38
  };

  explicit JazykLexer(antlr4::CharStream *input);

  ~JazykLexer() override;


  std::string getGrammarFileName() const override;

  const std::vector<std::string>& getRuleNames() const override;

  const std::vector<std::string>& getChannelNames() const override;

  const std::vector<std::string>& getModeNames() const override;

  const antlr4::dfa::Vocabulary& getVocabulary() const override;

  antlr4::atn::SerializedATNView getSerializedATN() const override;

  const antlr4::atn::ATN& getATN() const override;

  // By default the static state used to implement the lexer is lazily initialized during the first
  // call to the constructor. You can call this function if you wish to initialize the static state
  // ahead of time.
  static void initialize();

private:

  // Individual action functions triggered by action() above.

  // Individual semantic predicate functions triggered by sempred() above.

};

