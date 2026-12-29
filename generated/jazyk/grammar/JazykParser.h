
// Generated from jazyk/grammar/Jazyk.g4 by ANTLR 4.13.2

#pragma once


#include "antlr4-runtime.h"




class  JazykParser : public antlr4::Parser {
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

  enum {
    RuleProgram = 0, RuleStatement = 1, RuleVariableDeclaration = 2, RuleConstantDeclaration = 3, 
    RuleType = 4, RuleAssignment = 5, RuleChainedAssignment = 6, RuleMultipleAssignment = 7, 
    RuleIfStatement = 8, RuleWhileStatement = 9, RuleForStatement = 10, 
    RuleRepeatUntilStatement = 11, RuleDoWhileStatement = 12, RuleSwitchStatement = 13, 
    RuleCaseClause = 14, RuleStatementList = 15, RuleReadStatement = 16, 
    RuleWriteStatement = 17, RuleProcedureDeclaration = 18, RuleParameterList = 19, 
    RuleParameterDeclaration = 20, RuleProcedureCall = 21, RuleArgumentList = 22, 
    RuleExpression = 23, RuleLogicalOr = 24, RuleLogicalAnd = 25, RuleComparison = 26, 
    RuleAdditive = 27, RuleMultiplicative = 28, RuleUnary = 29, RulePrimary = 30, 
    RuleSeparators = 31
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
  class ChainedAssignmentContext;
  class MultipleAssignmentContext;
  class IfStatementContext;
  class WhileStatementContext;
  class ForStatementContext;
  class RepeatUntilStatementContext;
  class DoWhileStatementContext;
  class SwitchStatementContext;
  class CaseClauseContext;
  class StatementListContext;
  class ReadStatementContext;
  class WriteStatementContext;
  class ProcedureDeclarationContext;
  class ParameterListContext;
  class ParameterDeclarationContext;
  class ProcedureCallContext;
  class ArgumentListContext;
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
    ChainedAssignmentContext *chainedAssignment();
    AssignmentContext *assignment();
    MultipleAssignmentContext *multipleAssignment();
    IfStatementContext *ifStatement();
    WhileStatementContext *whileStatement();
    ForStatementContext *forStatement();
    RepeatUntilStatementContext *repeatUntilStatement();
    DoWhileStatementContext *doWhileStatement();
    SwitchStatementContext *switchStatement();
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

  class  ChainedAssignmentContext : public antlr4::ParserRuleContext {
  public:
    ChainedAssignmentContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<antlr4::tree::TerminalNode *> IDENTIFIER();
    antlr4::tree::TerminalNode* IDENTIFIER(size_t i);
    std::vector<antlr4::tree::TerminalNode *> JE();
    antlr4::tree::TerminalNode* JE(size_t i);
    ExpressionContext *expression();


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  ChainedAssignmentContext* chainedAssignment();

  class  MultipleAssignmentContext : public antlr4::ParserRuleContext {
  public:
    MultipleAssignmentContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<antlr4::tree::TerminalNode *> IDENTIFIER();
    antlr4::tree::TerminalNode* IDENTIFIER(size_t i);
    antlr4::tree::TerminalNode *JE();
    std::vector<ExpressionContext *> expression();
    ExpressionContext* expression(size_t i);
    std::vector<antlr4::tree::TerminalNode *> COMMA();
    antlr4::tree::TerminalNode* COMMA(size_t i);


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  MultipleAssignmentContext* multipleAssignment();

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

  class  ForStatementContext : public antlr4::ParserRuleContext {
  public:
    ForStatementContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *PRO();
    antlr4::tree::TerminalNode *IDENTIFIER();
    antlr4::tree::TerminalNode *OD();
    std::vector<ExpressionContext *> expression();
    ExpressionContext* expression(size_t i);
    antlr4::tree::TerminalNode *DO();
    antlr4::tree::TerminalNode *DELEJ();
    StatementListContext *statementList();
    antlr4::tree::TerminalNode *KONEC();
    std::vector<SeparatorsContext *> separators();
    SeparatorsContext* separators(size_t i);


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  ForStatementContext* forStatement();

  class  RepeatUntilStatementContext : public antlr4::ParserRuleContext {
  public:
    RepeatUntilStatementContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *OPAKUJ();
    StatementListContext *statementList();
    antlr4::tree::TerminalNode *DOKUD();
    ExpressionContext *expression();
    std::vector<SeparatorsContext *> separators();
    SeparatorsContext* separators(size_t i);


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  RepeatUntilStatementContext* repeatUntilStatement();

  class  DoWhileStatementContext : public antlr4::ParserRuleContext {
  public:
    DoWhileStatementContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *DELEJ();
    StatementListContext *statementList();
    antlr4::tree::TerminalNode *DOKUD();
    ExpressionContext *expression();
    std::vector<SeparatorsContext *> separators();
    SeparatorsContext* separators(size_t i);


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  DoWhileStatementContext* doWhileStatement();

  class  SwitchStatementContext : public antlr4::ParserRuleContext {
  public:
    SwitchStatementContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *VYBER();
    ExpressionContext *expression();
    antlr4::tree::TerminalNode *KONEC();
    std::vector<SeparatorsContext *> separators();
    SeparatorsContext* separators(size_t i);
    std::vector<CaseClauseContext *> caseClause();
    CaseClauseContext* caseClause(size_t i);
    antlr4::tree::TerminalNode *JINAK();
    antlr4::tree::TerminalNode *DVOJBODKA();
    StatementListContext *statementList();


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  SwitchStatementContext* switchStatement();

  class  CaseClauseContext : public antlr4::ParserRuleContext {
  public:
    CaseClauseContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *PRIPAD();
    antlr4::tree::TerminalNode *INTEGER();
    antlr4::tree::TerminalNode *DVOJBODKA();
    StatementListContext *statementList();
    std::vector<SeparatorsContext *> separators();
    SeparatorsContext* separators(size_t i);


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  CaseClauseContext* caseClause();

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
    antlr4::tree::TerminalNode *LPAREN();
    antlr4::tree::TerminalNode *RPAREN();
    std::vector<SeparatorsContext *> separators();
    SeparatorsContext* separators(size_t i);
    ParameterListContext *parameterList();


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  ProcedureDeclarationContext* procedureDeclaration();

  class  ParameterListContext : public antlr4::ParserRuleContext {
  public:
    ParameterListContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<ParameterDeclarationContext *> parameterDeclaration();
    ParameterDeclarationContext* parameterDeclaration(size_t i);
    std::vector<antlr4::tree::TerminalNode *> COMMA();
    antlr4::tree::TerminalNode* COMMA(size_t i);


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  ParameterListContext* parameterList();

  class  ParameterDeclarationContext : public antlr4::ParserRuleContext {
  public:
    ParameterDeclarationContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    TypeContext *type();
    antlr4::tree::TerminalNode *IDENTIFIER();


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  ParameterDeclarationContext* parameterDeclaration();

  class  ProcedureCallContext : public antlr4::ParserRuleContext {
  public:
    ProcedureCallContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *ZAVOLEJ();
    antlr4::tree::TerminalNode *IDENTIFIER();
    antlr4::tree::TerminalNode *LPAREN();
    antlr4::tree::TerminalNode *RPAREN();
    ArgumentListContext *argumentList();


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  ProcedureCallContext* procedureCall();

  class  ArgumentListContext : public antlr4::ParserRuleContext {
  public:
    ArgumentListContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<ExpressionContext *> expression();
    ExpressionContext* expression(size_t i);
    std::vector<antlr4::tree::TerminalNode *> COMMA();
    antlr4::tree::TerminalNode* COMMA(size_t i);


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  ArgumentListContext* argumentList();

  class  ExpressionContext : public antlr4::ParserRuleContext {
  public:
    ExpressionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    LogicalOrContext *logicalOr();
    antlr4::tree::TerminalNode *QUESTION();
    std::vector<ExpressionContext *> expression();
    ExpressionContext* expression(size_t i);
    antlr4::tree::TerminalNode *DVOJBODKA();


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

