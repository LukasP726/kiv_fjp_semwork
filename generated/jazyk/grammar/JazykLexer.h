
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
    VRACI = 24, VRAT = 25, JE_VETSI_NEBO_ROVNO = 26, JE_MENSI_NEBO_ROVNO = 27, 
    JE_VETSI_NEZ = 28, JE_MENSI_NEZ = 29, JE_ROVNO = 30, NENI_ROVNO = 31, 
    PLUS = 32, MINUS = 33, KRAT = 34, DELENO = 35, NEBO = 36, NE = 37, A = 38, 
    JE = 39, LPAREN = 40, RPAREN = 41, SEMICOLON = 42, QUESTION = 43, COMMA = 44, 
    INTEGER = 45, IDENTIFIER = 46, COMMENT = 47, NEWLINE = 48, WS = 49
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

