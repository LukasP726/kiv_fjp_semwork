
// Generated from jazyk/grammar/Jazyk.g4 by ANTLR 4.13.2

#pragma once


#include "antlr4-runtime.h"




class  JazykParser : public antlr4::Parser {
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

  enum {
    RuleProgram = 0, RuleStatement = 1, RuleVariableDeclaration = 2, RuleConstantDeclaration = 3, 
    RuleType = 4, RuleAssignment = 5, RuleIfStatement = 6, RuleWhileStatement = 7, 
    RuleStatementList = 8, RuleReadStatement = 9, RuleWriteStatement = 10, 
    RuleProcedureDeclaration = 11, RuleProcedureCall = 12, RuleExpression = 13, 
    RuleLogicalOr = 14, RuleLogicalAnd = 15, RuleComparison = 16, RuleAdditive = 17, 
    RuleMultiplicative = 18, RuleUnary = 19, RulePrimary = 20, RuleSeparators = 21
  };

  explicit JazykParser(antlr4::TokenStream *input);

  JazykParser(antlr4::TokenStream *input, const antlr4::atn::ParserATNSimulatorOptions &options);

  ~JazykParser() override;

  std::string getGrammarFileName() const override;

  const antlr4::atn::ATN& getATN() const override;

  const std::vector<std::string>& getRuleNames() const override;

  const antlr4::dfa::Vocabulary& getVocabulary() const override;

  antlr4::atn::SerializedATNView getSerializedATN() const override;


  class ProgramContext;
  class StatementContext;
  class VariableDeclarationContext;
  class ConstantDeclarationContext;
  class TypeContext;
  class AssignmentContext;
  class IfStatementContext;
  class WhileStatementContext;
  class StatementListContext;
  class ReadStatementContext;
  class WriteStatementContext;
  class ProcedureDeclarationContext;
  class ProcedureCallContext;
  class ExpressionContext;
  class LogicalOrContext;
  class LogicalAndContext;
  class ComparisonContext;
  class AdditiveContext;
  class MultiplicativeContext;
  class UnaryContext;
  class PrimaryContext;
  class SeparatorsContext; 

  class  ProgramContext : public antlr4::ParserRuleContext {
  public:
    ProgramContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *EOF();
    std::vector<SeparatorsContext *> separators();
    SeparatorsContext* separators(size_t i);
    std::vector<ProcedureDeclarationContext *> procedureDeclaration();
    ProcedureDeclarationContext* procedureDeclaration(size_t i);
    std::vector<StatementContext *> statement();
    StatementContext* statement(size_t i);


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  ProgramContext* program();

  class  StatementContext : public antlr4::ParserRuleContext {
  public:
    StatementContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    VariableDeclarationContext *variableDeclaration();
    ConstantDeclarationContext *constantDeclaration();
    AssignmentContext *assignment();
    IfStatementContext *ifStatement();
    WhileStatementContext *whileStatement();
    ReadStatementContext *readStatement();
    WriteStatementContext *writeStatement();
    ProcedureCallContext *procedureCall();


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  StatementContext* statement();

  class  VariableDeclarationContext : public antlr4::ParserRuleContext {
  public:
    VariableDeclarationContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    TypeContext *type();
    antlr4::tree::TerminalNode *PROMENNA();
    antlr4::tree::TerminalNode *IDENTIFIER();
    antlr4::tree::TerminalNode *JE();
    ExpressionContext *expression();


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  VariableDeclarationContext* variableDeclaration();

  class  ConstantDeclarationContext : public antlr4::ParserRuleContext {
  public:
    ConstantDeclarationContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    TypeContext *type();
    antlr4::tree::TerminalNode *KONSTANTA();
    antlr4::tree::TerminalNode *IDENTIFIER();
    antlr4::tree::TerminalNode *JE();
    ExpressionContext *expression();


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  ConstantDeclarationContext* constantDeclaration();

  class  TypeContext : public antlr4::ParserRuleContext {
  public:
    TypeContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *CELOCISSELNA();
    antlr4::tree::TerminalNode *LOGICKA();


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  TypeContext* type();

  class  AssignmentContext : public antlr4::ParserRuleContext {
  public:
    AssignmentContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *IDENTIFIER();
    antlr4::tree::TerminalNode *JE();
    ExpressionContext *expression();


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  AssignmentContext* assignment();

  class  IfStatementContext : public antlr4::ParserRuleContext {
  public:
    IfStatementContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *POKUD();
    ExpressionContext *expression();
    antlr4::tree::TerminalNode *PAK();
    std::vector<StatementListContext *> statementList();
    StatementListContext* statementList(size_t i);
    antlr4::tree::TerminalNode *KONEC();
    std::vector<SeparatorsContext *> separators();
    SeparatorsContext* separators(size_t i);
    antlr4::tree::TerminalNode *JINAK();


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  IfStatementContext* ifStatement();

  class  WhileStatementContext : public antlr4::ParserRuleContext {
  public:
    WhileStatementContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *DOKUD();
    ExpressionContext *expression();
    antlr4::tree::TerminalNode *DELEJ();
    StatementListContext *statementList();
    antlr4::tree::TerminalNode *KONEC();
    std::vector<SeparatorsContext *> separators();
    SeparatorsContext* separators(size_t i);


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  WhileStatementContext* whileStatement();

  class  StatementListContext : public antlr4::ParserRuleContext {
  public:
    StatementListContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<StatementContext *> statement();
    StatementContext* statement(size_t i);
    std::vector<SeparatorsContext *> separators();
    SeparatorsContext* separators(size_t i);


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  StatementListContext* statementList();

  class  ReadStatementContext : public antlr4::ParserRuleContext {
  public:
    ReadStatementContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *PRECTI();
    antlr4::tree::TerminalNode *IDENTIFIER();


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  ReadStatementContext* readStatement();

  class  WriteStatementContext : public antlr4::ParserRuleContext {
  public:
    WriteStatementContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *VYPIS();
    ExpressionContext *expression();


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  WriteStatementContext* writeStatement();

  class  ProcedureDeclarationContext : public antlr4::ParserRuleContext {
  public:
    ProcedureDeclarationContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *PROCEDURA();
    antlr4::tree::TerminalNode *IDENTIFIER();
    StatementListContext *statementList();
    antlr4::tree::TerminalNode *KONEC();
    std::vector<SeparatorsContext *> separators();
    SeparatorsContext* separators(size_t i);


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  ProcedureDeclarationContext* procedureDeclaration();

  class  ProcedureCallContext : public antlr4::ParserRuleContext {
  public:
    ProcedureCallContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *ZAVOLEJ();
    antlr4::tree::TerminalNode *IDENTIFIER();


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  ProcedureCallContext* procedureCall();

  class  ExpressionContext : public antlr4::ParserRuleContext {
  public:
    ExpressionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    LogicalOrContext *logicalOr();


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  ExpressionContext* expression();

  class  LogicalOrContext : public antlr4::ParserRuleContext {
  public:
    LogicalOrContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<LogicalAndContext *> logicalAnd();
    LogicalAndContext* logicalAnd(size_t i);
    std::vector<antlr4::tree::TerminalNode *> NEBO();
    antlr4::tree::TerminalNode* NEBO(size_t i);


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  LogicalOrContext* logicalOr();

  class  LogicalAndContext : public antlr4::ParserRuleContext {
  public:
    LogicalAndContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<ComparisonContext *> comparison();
    ComparisonContext* comparison(size_t i);
    std::vector<antlr4::tree::TerminalNode *> A();
    antlr4::tree::TerminalNode* A(size_t i);


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  LogicalAndContext* logicalAnd();

  class  ComparisonContext : public antlr4::ParserRuleContext {
  public:
    ComparisonContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<AdditiveContext *> additive();
    AdditiveContext* additive(size_t i);
    antlr4::tree::TerminalNode *JE_ROVNO();
    antlr4::tree::TerminalNode *NENI_ROVNO();
    antlr4::tree::TerminalNode *JE_VETSI_NEZ();
    antlr4::tree::TerminalNode *JE_MENSI_NEZ();
    antlr4::tree::TerminalNode *JE_VETSI_NEBO_ROVNO();
    antlr4::tree::TerminalNode *JE_MENSI_NEBO_ROVNO();


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  ComparisonContext* comparison();

  class  AdditiveContext : public antlr4::ParserRuleContext {
  public:
    AdditiveContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<MultiplicativeContext *> multiplicative();
    MultiplicativeContext* multiplicative(size_t i);
    std::vector<antlr4::tree::TerminalNode *> PLUS();
    antlr4::tree::TerminalNode* PLUS(size_t i);
    std::vector<antlr4::tree::TerminalNode *> MINUS();
    antlr4::tree::TerminalNode* MINUS(size_t i);


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  AdditiveContext* additive();

  class  MultiplicativeContext : public antlr4::ParserRuleContext {
  public:
    MultiplicativeContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<UnaryContext *> unary();
    UnaryContext* unary(size_t i);
    std::vector<antlr4::tree::TerminalNode *> KRAT();
    antlr4::tree::TerminalNode* KRAT(size_t i);
    std::vector<antlr4::tree::TerminalNode *> DELENO();
    antlr4::tree::TerminalNode* DELENO(size_t i);


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  MultiplicativeContext* multiplicative();

  class  UnaryContext : public antlr4::ParserRuleContext {
  public:
    UnaryContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *NE();
    UnaryContext *unary();
    antlr4::tree::TerminalNode *MINUS();
    PrimaryContext *primary();


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  UnaryContext* unary();

  class  PrimaryContext : public antlr4::ParserRuleContext {
  public:
    PrimaryContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *INTEGER();
    antlr4::tree::TerminalNode *PRAVDA();
    antlr4::tree::TerminalNode *NEPRAVDA();
    antlr4::tree::TerminalNode *IDENTIFIER();
    antlr4::tree::TerminalNode *LPAREN();
    ExpressionContext *expression();
    antlr4::tree::TerminalNode *RPAREN();


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  PrimaryContext* primary();

  class  SeparatorsContext : public antlr4::ParserRuleContext {
  public:
    SeparatorsContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<antlr4::tree::TerminalNode *> NEWLINE();
    antlr4::tree::TerminalNode* NEWLINE(size_t i);
    std::vector<antlr4::tree::TerminalNode *> SEMICOLON();
    antlr4::tree::TerminalNode* SEMICOLON(size_t i);


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  SeparatorsContext* separators();


  // By default the static state used to implement the parser is lazily initialized during the first
  // call to the constructor. You can call this function if you wish to initialize the static state
  // ahead of time.
  static void initialize();

private:
};

