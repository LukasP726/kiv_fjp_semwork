
// Generated from jazyk/grammar/Jazyk.g4 by ANTLR 4.13.2

#pragma once


#include "antlr4-runtime.h"




class  JazykLexer : public antlr4::Lexer {
public:
  enum {
    PROCEDURA = 1, ZAVOLEJ = 2, CELOCISSELNA = 3, LOGICKA = 4, PROMENNA = 5, 
    KONSTANTA = 6, POKUD = 7, PAK = 8, JINAK = 9, DOKUD = 10, PRO = 11, 
    OD = 12, DO = 13, DELEJ = 14, KONEC = 15, OPAKUJ = 16, VYBER = 17, PRIPAD = 18, 
    DVOJBODKA = 19, PRECTI = 20, VYPIS = 21, PRAVDA = 22, NEPRAVDA = 23, 
    JE_VETSI_NEBO_ROVNO = 24, JE_MENSI_NEBO_ROVNO = 25, JE_VETSI_NEZ = 26, 
    JE_MENSI_NEZ = 27, JE_ROVNO = 28, NENI_ROVNO = 29, PLUS = 30, MINUS = 31, 
    KRAT = 32, DELENO = 33, NEBO = 34, NE = 35, A = 36, JE = 37, LPAREN = 38, 
    RPAREN = 39, SEMICOLON = 40, QUESTION = 41, COMMA = 42, INTEGER = 43, 
    IDENTIFIER = 44, COMMENT = 45, NEWLINE = 46, WS = 47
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

