
// Generated from jazyk/grammar/Jazyk.g4 by ANTLR 4.13.2

#pragma once


#include "antlr4-runtime.h"




class  JazykLexer : public antlr4::Lexer {
public:
  enum {
    CELOCISSELNA = 1, LOGICKA = 2, PROMENNA = 3, KONSTANTA = 4, POKUD = 5, 
    PAK = 6, JINAK = 7, DOKUD = 8, DELEJ = 9, KONEC = 10, PRECTI = 11, VYPIS = 12, 
    PRAVDA = 13, NEPRAVDA = 14, JE_VETSI_NEBO_ROVNO = 15, JE_MENSI_NEBO_ROVNO = 16, 
    JE_VETSI_NEZ = 17, JE_MENSI_NEZ = 18, JE_ROVNO = 19, NENI_ROVNO = 20, 
    PLUS = 21, MINUS = 22, KRAT = 23, DELENO = 24, NEBO = 25, NE = 26, A = 27, 
    JE = 28, LPAREN = 29, RPAREN = 30, SEMICOLON = 31, INTEGER = 32, IDENTIFIER = 33, 
    COMMENT = 34, NEWLINE = 35, WS = 36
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

