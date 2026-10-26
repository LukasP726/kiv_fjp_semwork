
// Generated from jazyk/grammar/Jazyk.g4 by ANTLR 4.13.2


#include "JazykVisitor.h"

#include "JazykParser.h"


using namespace antlrcpp;

using namespace antlr4;

namespace {

struct JazykParserStaticData final {
  JazykParserStaticData(std::vector<std::string> ruleNames,
                        std::vector<std::string> literalNames,
                        std::vector<std::string> symbolicNames)
      : ruleNames(std::move(ruleNames)), literalNames(std::move(literalNames)),
        symbolicNames(std::move(symbolicNames)),
        vocabulary(this->literalNames, this->symbolicNames) {}

  JazykParserStaticData(const JazykParserStaticData&) = delete;
  JazykParserStaticData(JazykParserStaticData&&) = delete;
  JazykParserStaticData& operator=(const JazykParserStaticData&) = delete;
  JazykParserStaticData& operator=(JazykParserStaticData&&) = delete;

  std::vector<antlr4::dfa::DFA> decisionToDFA;
  antlr4::atn::PredictionContextCache sharedContextCache;
  const std::vector<std::string> ruleNames;
  const std::vector<std::string> literalNames;
  const std::vector<std::string> symbolicNames;
  const antlr4::dfa::Vocabulary vocabulary;
  antlr4::atn::SerializedATNView serializedATN;
  std::unique_ptr<antlr4::atn::ATN> atn;
};

::antlr4::internal::OnceFlag jazykParserOnceFlag;
#if ANTLR4_USE_THREAD_LOCAL_CACHE
static thread_local
#endif
std::unique_ptr<JazykParserStaticData> jazykParserStaticData = nullptr;

void jazykParserInitialize() {
#if ANTLR4_USE_THREAD_LOCAL_CACHE
  if (jazykParserStaticData != nullptr) {
    return;
  }
#else
  assert(jazykParserStaticData == nullptr);
#endif
  auto staticData = std::make_unique<JazykParserStaticData>(
    std::vector<std::string>{
      "program", "statement", "variableDeclaration", "constantDeclaration", 
      "type", "assignment", "ifStatement", "whileStatement", "statementList", 
      "readStatement", "writeStatement", "expression", "logicalOr", "logicalAnd", 
      "comparison", "additive", "multiplicative", "unary", "primary", "separators"
    },
    std::vector<std::string>{
      "", "'celo\\u010D\\u00EDseln\\u00E1'", "'logick\\u00E1'", "'prom\\u011Bnn\\u00E1'", 
      "'konstanta'", "'pokud'", "'pak'", "'jinak'", "'dokud'", "'d\\u011Blej'", 
      "'konec'", "'p\\u0159e\\u010Dti'", "'vypi\\u0161'", "'pravda'", "'nepravda'", 
      "'je v\\u011Bt\\u0161\\u00ED nebo rovno'", "'je men\\u0161\\u00ED nebo rovno'", 
      "'je v\\u011Bt\\u0161\\u00ED ne\\u017E'", "'je men\\u0161\\u00ED ne\\u017E'", 
      "'je rovno'", "'nen\\u00ED rovno'", "'plus'", "'m\\u00EDnus'", "'kr\\u00E1t'", 
      "'d\\u011Bleno'", "'nebo'", "'ne'", "'a'", "'je'", "'('", "')'", "';'"
    },
    std::vector<std::string>{
      "", "CELOCISSELNA", "LOGICKA", "PROMENNA", "KONSTANTA", "POKUD", "PAK", 
      "JINAK", "DOKUD", "DELEJ", "KONEC", "PRECTI", "VYPIS", "PRAVDA", "NEPRAVDA", 
      "JE_VETSI_NEBO_ROVNO", "JE_MENSI_NEBO_ROVNO", "JE_VETSI_NEZ", "JE_MENSI_NEZ", 
      "JE_ROVNO", "NENI_ROVNO", "PLUS", "MINUS", "KRAT", "DELENO", "NEBO", 
      "NE", "A", "JE", "LPAREN", "RPAREN", "SEMICOLON", "INTEGER", "IDENTIFIER", 
      "COMMENT", "NEWLINE", "WS"
    }
  );
  static const int32_t serializedATNSegment[] = {
  	4,1,36,201,2,0,7,0,2,1,7,1,2,2,7,2,2,3,7,3,2,4,7,4,2,5,7,5,2,6,7,6,2,
  	7,7,7,2,8,7,8,2,9,7,9,2,10,7,10,2,11,7,11,2,12,7,12,2,13,7,13,2,14,7,
  	14,2,15,7,15,2,16,7,16,2,17,7,17,2,18,7,18,2,19,7,19,1,0,5,0,42,8,0,10,
  	0,12,0,45,9,0,1,0,1,0,5,0,49,8,0,10,0,12,0,52,9,0,5,0,54,8,0,10,0,12,
  	0,57,9,0,1,0,1,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,3,1,68,8,1,1,2,1,2,1,2,1,
  	2,1,2,1,2,1,3,1,3,1,3,1,3,1,3,1,3,1,4,1,4,1,5,1,5,1,5,1,5,1,6,1,6,1,6,
  	1,6,5,6,92,8,6,10,6,12,6,95,9,6,1,6,1,6,1,6,5,6,100,8,6,10,6,12,6,103,
  	9,6,1,6,3,6,106,8,6,1,6,1,6,1,7,1,7,1,7,1,7,5,7,114,8,7,10,7,12,7,117,
  	9,7,1,7,1,7,1,7,1,8,1,8,5,8,124,8,8,10,8,12,8,127,9,8,5,8,129,8,8,10,
  	8,12,8,132,9,8,1,9,1,9,1,9,1,10,1,10,1,10,1,11,1,11,1,12,1,12,1,12,5,
  	12,145,8,12,10,12,12,12,148,9,12,1,13,1,13,1,13,5,13,153,8,13,10,13,12,
  	13,156,9,13,1,14,1,14,1,14,3,14,161,8,14,1,15,1,15,1,15,5,15,166,8,15,
  	10,15,12,15,169,9,15,1,16,1,16,1,16,5,16,174,8,16,10,16,12,16,177,9,16,
  	1,17,1,17,1,17,1,17,1,17,3,17,184,8,17,1,18,1,18,1,18,1,18,1,18,1,18,
  	1,18,1,18,3,18,194,8,18,1,19,4,19,197,8,19,11,19,12,19,198,1,19,0,0,20,
  	0,2,4,6,8,10,12,14,16,18,20,22,24,26,28,30,32,34,36,38,0,5,1,0,1,2,1,
  	0,15,20,1,0,21,22,1,0,23,24,2,0,31,31,35,35,207,0,43,1,0,0,0,2,67,1,0,
  	0,0,4,69,1,0,0,0,6,75,1,0,0,0,8,81,1,0,0,0,10,83,1,0,0,0,12,87,1,0,0,
  	0,14,109,1,0,0,0,16,130,1,0,0,0,18,133,1,0,0,0,20,136,1,0,0,0,22,139,
  	1,0,0,0,24,141,1,0,0,0,26,149,1,0,0,0,28,157,1,0,0,0,30,162,1,0,0,0,32,
  	170,1,0,0,0,34,183,1,0,0,0,36,193,1,0,0,0,38,196,1,0,0,0,40,42,3,38,19,
  	0,41,40,1,0,0,0,42,45,1,0,0,0,43,41,1,0,0,0,43,44,1,0,0,0,44,55,1,0,0,
  	0,45,43,1,0,0,0,46,50,3,2,1,0,47,49,3,38,19,0,48,47,1,0,0,0,49,52,1,0,
  	0,0,50,48,1,0,0,0,50,51,1,0,0,0,51,54,1,0,0,0,52,50,1,0,0,0,53,46,1,0,
  	0,0,54,57,1,0,0,0,55,53,1,0,0,0,55,56,1,0,0,0,56,58,1,0,0,0,57,55,1,0,
  	0,0,58,59,5,0,0,1,59,1,1,0,0,0,60,68,3,4,2,0,61,68,3,6,3,0,62,68,3,10,
  	5,0,63,68,3,12,6,0,64,68,3,14,7,0,65,68,3,18,9,0,66,68,3,20,10,0,67,60,
  	1,0,0,0,67,61,1,0,0,0,67,62,1,0,0,0,67,63,1,0,0,0,67,64,1,0,0,0,67,65,
  	1,0,0,0,67,66,1,0,0,0,68,3,1,0,0,0,69,70,3,8,4,0,70,71,5,3,0,0,71,72,
  	5,33,0,0,72,73,5,28,0,0,73,74,3,22,11,0,74,5,1,0,0,0,75,76,3,8,4,0,76,
  	77,5,4,0,0,77,78,5,33,0,0,78,79,5,28,0,0,79,80,3,22,11,0,80,7,1,0,0,0,
  	81,82,7,0,0,0,82,9,1,0,0,0,83,84,5,33,0,0,84,85,5,28,0,0,85,86,3,22,11,
  	0,86,11,1,0,0,0,87,88,5,5,0,0,88,89,3,22,11,0,89,93,5,6,0,0,90,92,3,38,
  	19,0,91,90,1,0,0,0,92,95,1,0,0,0,93,91,1,0,0,0,93,94,1,0,0,0,94,96,1,
  	0,0,0,95,93,1,0,0,0,96,105,3,16,8,0,97,101,5,7,0,0,98,100,3,38,19,0,99,
  	98,1,0,0,0,100,103,1,0,0,0,101,99,1,0,0,0,101,102,1,0,0,0,102,104,1,0,
  	0,0,103,101,1,0,0,0,104,106,3,16,8,0,105,97,1,0,0,0,105,106,1,0,0,0,106,
  	107,1,0,0,0,107,108,5,10,0,0,108,13,1,0,0,0,109,110,5,8,0,0,110,111,3,
  	22,11,0,111,115,5,9,0,0,112,114,3,38,19,0,113,112,1,0,0,0,114,117,1,0,
  	0,0,115,113,1,0,0,0,115,116,1,0,0,0,116,118,1,0,0,0,117,115,1,0,0,0,118,
  	119,3,16,8,0,119,120,5,10,0,0,120,15,1,0,0,0,121,125,3,2,1,0,122,124,
  	3,38,19,0,123,122,1,0,0,0,124,127,1,0,0,0,125,123,1,0,0,0,125,126,1,0,
  	0,0,126,129,1,0,0,0,127,125,1,0,0,0,128,121,1,0,0,0,129,132,1,0,0,0,130,
  	128,1,0,0,0,130,131,1,0,0,0,131,17,1,0,0,0,132,130,1,0,0,0,133,134,5,
  	11,0,0,134,135,5,33,0,0,135,19,1,0,0,0,136,137,5,12,0,0,137,138,3,22,
  	11,0,138,21,1,0,0,0,139,140,3,24,12,0,140,23,1,0,0,0,141,146,3,26,13,
  	0,142,143,5,25,0,0,143,145,3,26,13,0,144,142,1,0,0,0,145,148,1,0,0,0,
  	146,144,1,0,0,0,146,147,1,0,0,0,147,25,1,0,0,0,148,146,1,0,0,0,149,154,
  	3,28,14,0,150,151,5,27,0,0,151,153,3,28,14,0,152,150,1,0,0,0,153,156,
  	1,0,0,0,154,152,1,0,0,0,154,155,1,0,0,0,155,27,1,0,0,0,156,154,1,0,0,
  	0,157,160,3,30,15,0,158,159,7,1,0,0,159,161,3,30,15,0,160,158,1,0,0,0,
  	160,161,1,0,0,0,161,29,1,0,0,0,162,167,3,32,16,0,163,164,7,2,0,0,164,
  	166,3,32,16,0,165,163,1,0,0,0,166,169,1,0,0,0,167,165,1,0,0,0,167,168,
  	1,0,0,0,168,31,1,0,0,0,169,167,1,0,0,0,170,175,3,34,17,0,171,172,7,3,
  	0,0,172,174,3,34,17,0,173,171,1,0,0,0,174,177,1,0,0,0,175,173,1,0,0,0,
  	175,176,1,0,0,0,176,33,1,0,0,0,177,175,1,0,0,0,178,179,5,26,0,0,179,184,
  	3,34,17,0,180,181,5,22,0,0,181,184,3,34,17,0,182,184,3,36,18,0,183,178,
  	1,0,0,0,183,180,1,0,0,0,183,182,1,0,0,0,184,35,1,0,0,0,185,194,5,32,0,
  	0,186,194,5,13,0,0,187,194,5,14,0,0,188,194,5,33,0,0,189,190,5,29,0,0,
  	190,191,3,22,11,0,191,192,5,30,0,0,192,194,1,0,0,0,193,185,1,0,0,0,193,
  	186,1,0,0,0,193,187,1,0,0,0,193,188,1,0,0,0,193,189,1,0,0,0,194,37,1,
  	0,0,0,195,197,7,4,0,0,196,195,1,0,0,0,197,198,1,0,0,0,198,196,1,0,0,0,
  	198,199,1,0,0,0,199,39,1,0,0,0,18,43,50,55,67,93,101,105,115,125,130,
  	146,154,160,167,175,183,193,198
  };
  staticData->serializedATN = antlr4::atn::SerializedATNView(serializedATNSegment, sizeof(serializedATNSegment) / sizeof(serializedATNSegment[0]));

  antlr4::atn::ATNDeserializer deserializer;
  staticData->atn = deserializer.deserialize(staticData->serializedATN);

  const size_t count = staticData->atn->getNumberOfDecisions();
  staticData->decisionToDFA.reserve(count);
  for (size_t i = 0; i < count; i++) { 
    staticData->decisionToDFA.emplace_back(staticData->atn->getDecisionState(i), i);
  }
  jazykParserStaticData = std::move(staticData);
}

}

JazykParser::JazykParser(TokenStream *input) : JazykParser(input, antlr4::atn::ParserATNSimulatorOptions()) {}

JazykParser::JazykParser(TokenStream *input, const antlr4::atn::ParserATNSimulatorOptions &options) : Parser(input) {
  JazykParser::initialize();
  _interpreter = new atn::ParserATNSimulator(this, *jazykParserStaticData->atn, jazykParserStaticData->decisionToDFA, jazykParserStaticData->sharedContextCache, options);
}

JazykParser::~JazykParser() {
  delete _interpreter;
}

const atn::ATN& JazykParser::getATN() const {
  return *jazykParserStaticData->atn;
}

std::string JazykParser::getGrammarFileName() const {
  return "Jazyk.g4";
}

const std::vector<std::string>& JazykParser::getRuleNames() const {
  return jazykParserStaticData->ruleNames;
}

const dfa::Vocabulary& JazykParser::getVocabulary() const {
  return jazykParserStaticData->vocabulary;
}

antlr4::atn::SerializedATNView JazykParser::getSerializedATN() const {
  return jazykParserStaticData->serializedATN;
}


//----------------- ProgramContext ------------------------------------------------------------------

JazykParser::ProgramContext::ProgramContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* JazykParser::ProgramContext::EOF() {
  return getToken(JazykParser::EOF, 0);
}

std::vector<JazykParser::SeparatorsContext *> JazykParser::ProgramContext::separators() {
  return getRuleContexts<JazykParser::SeparatorsContext>();
}

JazykParser::SeparatorsContext* JazykParser::ProgramContext::separators(size_t i) {
  return getRuleContext<JazykParser::SeparatorsContext>(i);
}

std::vector<JazykParser::StatementContext *> JazykParser::ProgramContext::statement() {
  return getRuleContexts<JazykParser::StatementContext>();
}

JazykParser::StatementContext* JazykParser::ProgramContext::statement(size_t i) {
  return getRuleContext<JazykParser::StatementContext>(i);
}


size_t JazykParser::ProgramContext::getRuleIndex() const {
  return JazykParser::RuleProgram;
}


std::any JazykParser::ProgramContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<JazykVisitor*>(visitor))
    return parserVisitor->visitProgram(this);
  else
    return visitor->visitChildren(this);
}

JazykParser::ProgramContext* JazykParser::program() {
  ProgramContext *_localctx = _tracker.createInstance<ProgramContext>(_ctx, getState());
  enterRule(_localctx, 0, JazykParser::RuleProgram);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(43);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == JazykParser::SEMICOLON

    || _la == JazykParser::NEWLINE) {
      setState(40);
      separators();
      setState(45);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(55);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & 8589941030) != 0)) {
      setState(46);
      statement();
      setState(50);
      _errHandler->sync(this);
      _la = _input->LA(1);
      while (_la == JazykParser::SEMICOLON

      || _la == JazykParser::NEWLINE) {
        setState(47);
        separators();
        setState(52);
        _errHandler->sync(this);
        _la = _input->LA(1);
      }
      setState(57);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(58);
    match(JazykParser::EOF);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- StatementContext ------------------------------------------------------------------

JazykParser::StatementContext::StatementContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

JazykParser::VariableDeclarationContext* JazykParser::StatementContext::variableDeclaration() {
  return getRuleContext<JazykParser::VariableDeclarationContext>(0);
}

JazykParser::ConstantDeclarationContext* JazykParser::StatementContext::constantDeclaration() {
  return getRuleContext<JazykParser::ConstantDeclarationContext>(0);
}

JazykParser::AssignmentContext* JazykParser::StatementContext::assignment() {
  return getRuleContext<JazykParser::AssignmentContext>(0);
}

JazykParser::IfStatementContext* JazykParser::StatementContext::ifStatement() {
  return getRuleContext<JazykParser::IfStatementContext>(0);
}

JazykParser::WhileStatementContext* JazykParser::StatementContext::whileStatement() {
  return getRuleContext<JazykParser::WhileStatementContext>(0);
}

JazykParser::ReadStatementContext* JazykParser::StatementContext::readStatement() {
  return getRuleContext<JazykParser::ReadStatementContext>(0);
}

JazykParser::WriteStatementContext* JazykParser::StatementContext::writeStatement() {
  return getRuleContext<JazykParser::WriteStatementContext>(0);
}


size_t JazykParser::StatementContext::getRuleIndex() const {
  return JazykParser::RuleStatement;
}


std::any JazykParser::StatementContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<JazykVisitor*>(visitor))
    return parserVisitor->visitStatement(this);
  else
    return visitor->visitChildren(this);
}

JazykParser::StatementContext* JazykParser::statement() {
  StatementContext *_localctx = _tracker.createInstance<StatementContext>(_ctx, getState());
  enterRule(_localctx, 2, JazykParser::RuleStatement);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(67);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 3, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(60);
      variableDeclaration();
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(61);
      constantDeclaration();
      break;
    }

    case 3: {
      enterOuterAlt(_localctx, 3);
      setState(62);
      assignment();
      break;
    }

    case 4: {
      enterOuterAlt(_localctx, 4);
      setState(63);
      ifStatement();
      break;
    }

    case 5: {
      enterOuterAlt(_localctx, 5);
      setState(64);
      whileStatement();
      break;
    }

    case 6: {
      enterOuterAlt(_localctx, 6);
      setState(65);
      readStatement();
      break;
    }

    case 7: {
      enterOuterAlt(_localctx, 7);
      setState(66);
      writeStatement();
      break;
    }

    default:
      break;
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- VariableDeclarationContext ------------------------------------------------------------------

JazykParser::VariableDeclarationContext::VariableDeclarationContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

JazykParser::TypeContext* JazykParser::VariableDeclarationContext::type() {
  return getRuleContext<JazykParser::TypeContext>(0);
}

tree::TerminalNode* JazykParser::VariableDeclarationContext::PROMENNA() {
  return getToken(JazykParser::PROMENNA, 0);
}

tree::TerminalNode* JazykParser::VariableDeclarationContext::IDENTIFIER() {
  return getToken(JazykParser::IDENTIFIER, 0);
}

tree::TerminalNode* JazykParser::VariableDeclarationContext::JE() {
  return getToken(JazykParser::JE, 0);
}

JazykParser::ExpressionContext* JazykParser::VariableDeclarationContext::expression() {
  return getRuleContext<JazykParser::ExpressionContext>(0);
}


size_t JazykParser::VariableDeclarationContext::getRuleIndex() const {
  return JazykParser::RuleVariableDeclaration;
}


std::any JazykParser::VariableDeclarationContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<JazykVisitor*>(visitor))
    return parserVisitor->visitVariableDeclaration(this);
  else
    return visitor->visitChildren(this);
}

JazykParser::VariableDeclarationContext* JazykParser::variableDeclaration() {
  VariableDeclarationContext *_localctx = _tracker.createInstance<VariableDeclarationContext>(_ctx, getState());
  enterRule(_localctx, 4, JazykParser::RuleVariableDeclaration);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(69);
    type();
    setState(70);
    match(JazykParser::PROMENNA);
    setState(71);
    match(JazykParser::IDENTIFIER);
    setState(72);
    match(JazykParser::JE);
    setState(73);
    expression();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ConstantDeclarationContext ------------------------------------------------------------------

JazykParser::ConstantDeclarationContext::ConstantDeclarationContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

JazykParser::TypeContext* JazykParser::ConstantDeclarationContext::type() {
  return getRuleContext<JazykParser::TypeContext>(0);
}

tree::TerminalNode* JazykParser::ConstantDeclarationContext::KONSTANTA() {
  return getToken(JazykParser::KONSTANTA, 0);
}

tree::TerminalNode* JazykParser::ConstantDeclarationContext::IDENTIFIER() {
  return getToken(JazykParser::IDENTIFIER, 0);
}

tree::TerminalNode* JazykParser::ConstantDeclarationContext::JE() {
  return getToken(JazykParser::JE, 0);
}

JazykParser::ExpressionContext* JazykParser::ConstantDeclarationContext::expression() {
  return getRuleContext<JazykParser::ExpressionContext>(0);
}


size_t JazykParser::ConstantDeclarationContext::getRuleIndex() const {
  return JazykParser::RuleConstantDeclaration;
}


std::any JazykParser::ConstantDeclarationContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<JazykVisitor*>(visitor))
    return parserVisitor->visitConstantDeclaration(this);
  else
    return visitor->visitChildren(this);
}

JazykParser::ConstantDeclarationContext* JazykParser::constantDeclaration() {
  ConstantDeclarationContext *_localctx = _tracker.createInstance<ConstantDeclarationContext>(_ctx, getState());
  enterRule(_localctx, 6, JazykParser::RuleConstantDeclaration);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(75);
    type();
    setState(76);
    match(JazykParser::KONSTANTA);
    setState(77);
    match(JazykParser::IDENTIFIER);
    setState(78);
    match(JazykParser::JE);
    setState(79);
    expression();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- TypeContext ------------------------------------------------------------------

JazykParser::TypeContext::TypeContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* JazykParser::TypeContext::CELOCISSELNA() {
  return getToken(JazykParser::CELOCISSELNA, 0);
}

tree::TerminalNode* JazykParser::TypeContext::LOGICKA() {
  return getToken(JazykParser::LOGICKA, 0);
}


size_t JazykParser::TypeContext::getRuleIndex() const {
  return JazykParser::RuleType;
}


std::any JazykParser::TypeContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<JazykVisitor*>(visitor))
    return parserVisitor->visitType(this);
  else
    return visitor->visitChildren(this);
}

JazykParser::TypeContext* JazykParser::type() {
  TypeContext *_localctx = _tracker.createInstance<TypeContext>(_ctx, getState());
  enterRule(_localctx, 8, JazykParser::RuleType);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(81);
    _la = _input->LA(1);
    if (!(_la == JazykParser::CELOCISSELNA

    || _la == JazykParser::LOGICKA)) {
    _errHandler->recoverInline(this);
    }
    else {
      _errHandler->reportMatch(this);
      consume();
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- AssignmentContext ------------------------------------------------------------------

JazykParser::AssignmentContext::AssignmentContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* JazykParser::AssignmentContext::IDENTIFIER() {
  return getToken(JazykParser::IDENTIFIER, 0);
}

tree::TerminalNode* JazykParser::AssignmentContext::JE() {
  return getToken(JazykParser::JE, 0);
}

JazykParser::ExpressionContext* JazykParser::AssignmentContext::expression() {
  return getRuleContext<JazykParser::ExpressionContext>(0);
}


size_t JazykParser::AssignmentContext::getRuleIndex() const {
  return JazykParser::RuleAssignment;
}


std::any JazykParser::AssignmentContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<JazykVisitor*>(visitor))
    return parserVisitor->visitAssignment(this);
  else
    return visitor->visitChildren(this);
}

JazykParser::AssignmentContext* JazykParser::assignment() {
  AssignmentContext *_localctx = _tracker.createInstance<AssignmentContext>(_ctx, getState());
  enterRule(_localctx, 10, JazykParser::RuleAssignment);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(83);
    match(JazykParser::IDENTIFIER);
    setState(84);
    match(JazykParser::JE);
    setState(85);
    expression();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- IfStatementContext ------------------------------------------------------------------

JazykParser::IfStatementContext::IfStatementContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* JazykParser::IfStatementContext::POKUD() {
  return getToken(JazykParser::POKUD, 0);
}

JazykParser::ExpressionContext* JazykParser::IfStatementContext::expression() {
  return getRuleContext<JazykParser::ExpressionContext>(0);
}

tree::TerminalNode* JazykParser::IfStatementContext::PAK() {
  return getToken(JazykParser::PAK, 0);
}

std::vector<JazykParser::StatementListContext *> JazykParser::IfStatementContext::statementList() {
  return getRuleContexts<JazykParser::StatementListContext>();
}

JazykParser::StatementListContext* JazykParser::IfStatementContext::statementList(size_t i) {
  return getRuleContext<JazykParser::StatementListContext>(i);
}

tree::TerminalNode* JazykParser::IfStatementContext::KONEC() {
  return getToken(JazykParser::KONEC, 0);
}

std::vector<JazykParser::SeparatorsContext *> JazykParser::IfStatementContext::separators() {
  return getRuleContexts<JazykParser::SeparatorsContext>();
}

JazykParser::SeparatorsContext* JazykParser::IfStatementContext::separators(size_t i) {
  return getRuleContext<JazykParser::SeparatorsContext>(i);
}

tree::TerminalNode* JazykParser::IfStatementContext::JINAK() {
  return getToken(JazykParser::JINAK, 0);
}


size_t JazykParser::IfStatementContext::getRuleIndex() const {
  return JazykParser::RuleIfStatement;
}


std::any JazykParser::IfStatementContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<JazykVisitor*>(visitor))
    return parserVisitor->visitIfStatement(this);
  else
    return visitor->visitChildren(this);
}

JazykParser::IfStatementContext* JazykParser::ifStatement() {
  IfStatementContext *_localctx = _tracker.createInstance<IfStatementContext>(_ctx, getState());
  enterRule(_localctx, 12, JazykParser::RuleIfStatement);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(87);
    match(JazykParser::POKUD);
    setState(88);
    expression();
    setState(89);
    match(JazykParser::PAK);
    setState(93);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == JazykParser::SEMICOLON

    || _la == JazykParser::NEWLINE) {
      setState(90);
      separators();
      setState(95);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(96);
    statementList();
    setState(105);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == JazykParser::JINAK) {
      setState(97);
      match(JazykParser::JINAK);
      setState(101);
      _errHandler->sync(this);
      _la = _input->LA(1);
      while (_la == JazykParser::SEMICOLON

      || _la == JazykParser::NEWLINE) {
        setState(98);
        separators();
        setState(103);
        _errHandler->sync(this);
        _la = _input->LA(1);
      }
      setState(104);
      statementList();
    }
    setState(107);
    match(JazykParser::KONEC);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- WhileStatementContext ------------------------------------------------------------------

JazykParser::WhileStatementContext::WhileStatementContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* JazykParser::WhileStatementContext::DOKUD() {
  return getToken(JazykParser::DOKUD, 0);
}

JazykParser::ExpressionContext* JazykParser::WhileStatementContext::expression() {
  return getRuleContext<JazykParser::ExpressionContext>(0);
}

tree::TerminalNode* JazykParser::WhileStatementContext::DELEJ() {
  return getToken(JazykParser::DELEJ, 0);
}

JazykParser::StatementListContext* JazykParser::WhileStatementContext::statementList() {
  return getRuleContext<JazykParser::StatementListContext>(0);
}

tree::TerminalNode* JazykParser::WhileStatementContext::KONEC() {
  return getToken(JazykParser::KONEC, 0);
}

std::vector<JazykParser::SeparatorsContext *> JazykParser::WhileStatementContext::separators() {
  return getRuleContexts<JazykParser::SeparatorsContext>();
}

JazykParser::SeparatorsContext* JazykParser::WhileStatementContext::separators(size_t i) {
  return getRuleContext<JazykParser::SeparatorsContext>(i);
}


size_t JazykParser::WhileStatementContext::getRuleIndex() const {
  return JazykParser::RuleWhileStatement;
}


std::any JazykParser::WhileStatementContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<JazykVisitor*>(visitor))
    return parserVisitor->visitWhileStatement(this);
  else
    return visitor->visitChildren(this);
}

JazykParser::WhileStatementContext* JazykParser::whileStatement() {
  WhileStatementContext *_localctx = _tracker.createInstance<WhileStatementContext>(_ctx, getState());
  enterRule(_localctx, 14, JazykParser::RuleWhileStatement);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(109);
    match(JazykParser::DOKUD);
    setState(110);
    expression();
    setState(111);
    match(JazykParser::DELEJ);
    setState(115);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == JazykParser::SEMICOLON

    || _la == JazykParser::NEWLINE) {
      setState(112);
      separators();
      setState(117);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(118);
    statementList();
    setState(119);
    match(JazykParser::KONEC);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- StatementListContext ------------------------------------------------------------------

JazykParser::StatementListContext::StatementListContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<JazykParser::StatementContext *> JazykParser::StatementListContext::statement() {
  return getRuleContexts<JazykParser::StatementContext>();
}

JazykParser::StatementContext* JazykParser::StatementListContext::statement(size_t i) {
  return getRuleContext<JazykParser::StatementContext>(i);
}

std::vector<JazykParser::SeparatorsContext *> JazykParser::StatementListContext::separators() {
  return getRuleContexts<JazykParser::SeparatorsContext>();
}

JazykParser::SeparatorsContext* JazykParser::StatementListContext::separators(size_t i) {
  return getRuleContext<JazykParser::SeparatorsContext>(i);
}


size_t JazykParser::StatementListContext::getRuleIndex() const {
  return JazykParser::RuleStatementList;
}


std::any JazykParser::StatementListContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<JazykVisitor*>(visitor))
    return parserVisitor->visitStatementList(this);
  else
    return visitor->visitChildren(this);
}

JazykParser::StatementListContext* JazykParser::statementList() {
  StatementListContext *_localctx = _tracker.createInstance<StatementListContext>(_ctx, getState());
  enterRule(_localctx, 16, JazykParser::RuleStatementList);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(130);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & 8589941030) != 0)) {
      setState(121);
      statement();
      setState(125);
      _errHandler->sync(this);
      _la = _input->LA(1);
      while (_la == JazykParser::SEMICOLON

      || _la == JazykParser::NEWLINE) {
        setState(122);
        separators();
        setState(127);
        _errHandler->sync(this);
        _la = _input->LA(1);
      }
      setState(132);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ReadStatementContext ------------------------------------------------------------------

JazykParser::ReadStatementContext::ReadStatementContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* JazykParser::ReadStatementContext::PRECTI() {
  return getToken(JazykParser::PRECTI, 0);
}

tree::TerminalNode* JazykParser::ReadStatementContext::IDENTIFIER() {
  return getToken(JazykParser::IDENTIFIER, 0);
}


size_t JazykParser::ReadStatementContext::getRuleIndex() const {
  return JazykParser::RuleReadStatement;
}


std::any JazykParser::ReadStatementContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<JazykVisitor*>(visitor))
    return parserVisitor->visitReadStatement(this);
  else
    return visitor->visitChildren(this);
}

JazykParser::ReadStatementContext* JazykParser::readStatement() {
  ReadStatementContext *_localctx = _tracker.createInstance<ReadStatementContext>(_ctx, getState());
  enterRule(_localctx, 18, JazykParser::RuleReadStatement);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(133);
    match(JazykParser::PRECTI);
    setState(134);
    match(JazykParser::IDENTIFIER);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- WriteStatementContext ------------------------------------------------------------------

JazykParser::WriteStatementContext::WriteStatementContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* JazykParser::WriteStatementContext::VYPIS() {
  return getToken(JazykParser::VYPIS, 0);
}

JazykParser::ExpressionContext* JazykParser::WriteStatementContext::expression() {
  return getRuleContext<JazykParser::ExpressionContext>(0);
}


size_t JazykParser::WriteStatementContext::getRuleIndex() const {
  return JazykParser::RuleWriteStatement;
}


std::any JazykParser::WriteStatementContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<JazykVisitor*>(visitor))
    return parserVisitor->visitWriteStatement(this);
  else
    return visitor->visitChildren(this);
}

JazykParser::WriteStatementContext* JazykParser::writeStatement() {
  WriteStatementContext *_localctx = _tracker.createInstance<WriteStatementContext>(_ctx, getState());
  enterRule(_localctx, 20, JazykParser::RuleWriteStatement);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(136);
    match(JazykParser::VYPIS);
    setState(137);
    expression();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ExpressionContext ------------------------------------------------------------------

JazykParser::ExpressionContext::ExpressionContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

JazykParser::LogicalOrContext* JazykParser::ExpressionContext::logicalOr() {
  return getRuleContext<JazykParser::LogicalOrContext>(0);
}


size_t JazykParser::ExpressionContext::getRuleIndex() const {
  return JazykParser::RuleExpression;
}


std::any JazykParser::ExpressionContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<JazykVisitor*>(visitor))
    return parserVisitor->visitExpression(this);
  else
    return visitor->visitChildren(this);
}

JazykParser::ExpressionContext* JazykParser::expression() {
  ExpressionContext *_localctx = _tracker.createInstance<ExpressionContext>(_ctx, getState());
  enterRule(_localctx, 22, JazykParser::RuleExpression);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(139);
    logicalOr();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- LogicalOrContext ------------------------------------------------------------------

JazykParser::LogicalOrContext::LogicalOrContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<JazykParser::LogicalAndContext *> JazykParser::LogicalOrContext::logicalAnd() {
  return getRuleContexts<JazykParser::LogicalAndContext>();
}

JazykParser::LogicalAndContext* JazykParser::LogicalOrContext::logicalAnd(size_t i) {
  return getRuleContext<JazykParser::LogicalAndContext>(i);
}

std::vector<tree::TerminalNode *> JazykParser::LogicalOrContext::NEBO() {
  return getTokens(JazykParser::NEBO);
}

tree::TerminalNode* JazykParser::LogicalOrContext::NEBO(size_t i) {
  return getToken(JazykParser::NEBO, i);
}


size_t JazykParser::LogicalOrContext::getRuleIndex() const {
  return JazykParser::RuleLogicalOr;
}


std::any JazykParser::LogicalOrContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<JazykVisitor*>(visitor))
    return parserVisitor->visitLogicalOr(this);
  else
    return visitor->visitChildren(this);
}

JazykParser::LogicalOrContext* JazykParser::logicalOr() {
  LogicalOrContext *_localctx = _tracker.createInstance<LogicalOrContext>(_ctx, getState());
  enterRule(_localctx, 24, JazykParser::RuleLogicalOr);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(141);
    logicalAnd();
    setState(146);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == JazykParser::NEBO) {
      setState(142);
      match(JazykParser::NEBO);
      setState(143);
      logicalAnd();
      setState(148);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- LogicalAndContext ------------------------------------------------------------------

JazykParser::LogicalAndContext::LogicalAndContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<JazykParser::ComparisonContext *> JazykParser::LogicalAndContext::comparison() {
  return getRuleContexts<JazykParser::ComparisonContext>();
}

JazykParser::ComparisonContext* JazykParser::LogicalAndContext::comparison(size_t i) {
  return getRuleContext<JazykParser::ComparisonContext>(i);
}

std::vector<tree::TerminalNode *> JazykParser::LogicalAndContext::A() {
  return getTokens(JazykParser::A);
}

tree::TerminalNode* JazykParser::LogicalAndContext::A(size_t i) {
  return getToken(JazykParser::A, i);
}


size_t JazykParser::LogicalAndContext::getRuleIndex() const {
  return JazykParser::RuleLogicalAnd;
}


std::any JazykParser::LogicalAndContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<JazykVisitor*>(visitor))
    return parserVisitor->visitLogicalAnd(this);
  else
    return visitor->visitChildren(this);
}

JazykParser::LogicalAndContext* JazykParser::logicalAnd() {
  LogicalAndContext *_localctx = _tracker.createInstance<LogicalAndContext>(_ctx, getState());
  enterRule(_localctx, 26, JazykParser::RuleLogicalAnd);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(149);
    comparison();
    setState(154);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == JazykParser::A) {
      setState(150);
      match(JazykParser::A);
      setState(151);
      comparison();
      setState(156);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ComparisonContext ------------------------------------------------------------------

JazykParser::ComparisonContext::ComparisonContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<JazykParser::AdditiveContext *> JazykParser::ComparisonContext::additive() {
  return getRuleContexts<JazykParser::AdditiveContext>();
}

JazykParser::AdditiveContext* JazykParser::ComparisonContext::additive(size_t i) {
  return getRuleContext<JazykParser::AdditiveContext>(i);
}

tree::TerminalNode* JazykParser::ComparisonContext::JE_ROVNO() {
  return getToken(JazykParser::JE_ROVNO, 0);
}

tree::TerminalNode* JazykParser::ComparisonContext::NENI_ROVNO() {
  return getToken(JazykParser::NENI_ROVNO, 0);
}

tree::TerminalNode* JazykParser::ComparisonContext::JE_VETSI_NEZ() {
  return getToken(JazykParser::JE_VETSI_NEZ, 0);
}

tree::TerminalNode* JazykParser::ComparisonContext::JE_MENSI_NEZ() {
  return getToken(JazykParser::JE_MENSI_NEZ, 0);
}

tree::TerminalNode* JazykParser::ComparisonContext::JE_VETSI_NEBO_ROVNO() {
  return getToken(JazykParser::JE_VETSI_NEBO_ROVNO, 0);
}

tree::TerminalNode* JazykParser::ComparisonContext::JE_MENSI_NEBO_ROVNO() {
  return getToken(JazykParser::JE_MENSI_NEBO_ROVNO, 0);
}


size_t JazykParser::ComparisonContext::getRuleIndex() const {
  return JazykParser::RuleComparison;
}


std::any JazykParser::ComparisonContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<JazykVisitor*>(visitor))
    return parserVisitor->visitComparison(this);
  else
    return visitor->visitChildren(this);
}

JazykParser::ComparisonContext* JazykParser::comparison() {
  ComparisonContext *_localctx = _tracker.createInstance<ComparisonContext>(_ctx, getState());
  enterRule(_localctx, 28, JazykParser::RuleComparison);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(157);
    additive();
    setState(160);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & 2064384) != 0)) {
      setState(158);
      _la = _input->LA(1);
      if (!((((_la & ~ 0x3fULL) == 0) &&
        ((1ULL << _la) & 2064384) != 0))) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      setState(159);
      additive();
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- AdditiveContext ------------------------------------------------------------------

JazykParser::AdditiveContext::AdditiveContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<JazykParser::MultiplicativeContext *> JazykParser::AdditiveContext::multiplicative() {
  return getRuleContexts<JazykParser::MultiplicativeContext>();
}

JazykParser::MultiplicativeContext* JazykParser::AdditiveContext::multiplicative(size_t i) {
  return getRuleContext<JazykParser::MultiplicativeContext>(i);
}

std::vector<tree::TerminalNode *> JazykParser::AdditiveContext::PLUS() {
  return getTokens(JazykParser::PLUS);
}

tree::TerminalNode* JazykParser::AdditiveContext::PLUS(size_t i) {
  return getToken(JazykParser::PLUS, i);
}

std::vector<tree::TerminalNode *> JazykParser::AdditiveContext::MINUS() {
  return getTokens(JazykParser::MINUS);
}

tree::TerminalNode* JazykParser::AdditiveContext::MINUS(size_t i) {
  return getToken(JazykParser::MINUS, i);
}


size_t JazykParser::AdditiveContext::getRuleIndex() const {
  return JazykParser::RuleAdditive;
}


std::any JazykParser::AdditiveContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<JazykVisitor*>(visitor))
    return parserVisitor->visitAdditive(this);
  else
    return visitor->visitChildren(this);
}

JazykParser::AdditiveContext* JazykParser::additive() {
  AdditiveContext *_localctx = _tracker.createInstance<AdditiveContext>(_ctx, getState());
  enterRule(_localctx, 30, JazykParser::RuleAdditive);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(162);
    multiplicative();
    setState(167);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == JazykParser::PLUS

    || _la == JazykParser::MINUS) {
      setState(163);
      _la = _input->LA(1);
      if (!(_la == JazykParser::PLUS

      || _la == JazykParser::MINUS)) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      setState(164);
      multiplicative();
      setState(169);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- MultiplicativeContext ------------------------------------------------------------------

JazykParser::MultiplicativeContext::MultiplicativeContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<JazykParser::UnaryContext *> JazykParser::MultiplicativeContext::unary() {
  return getRuleContexts<JazykParser::UnaryContext>();
}

JazykParser::UnaryContext* JazykParser::MultiplicativeContext::unary(size_t i) {
  return getRuleContext<JazykParser::UnaryContext>(i);
}

std::vector<tree::TerminalNode *> JazykParser::MultiplicativeContext::KRAT() {
  return getTokens(JazykParser::KRAT);
}

tree::TerminalNode* JazykParser::MultiplicativeContext::KRAT(size_t i) {
  return getToken(JazykParser::KRAT, i);
}

std::vector<tree::TerminalNode *> JazykParser::MultiplicativeContext::DELENO() {
  return getTokens(JazykParser::DELENO);
}

tree::TerminalNode* JazykParser::MultiplicativeContext::DELENO(size_t i) {
  return getToken(JazykParser::DELENO, i);
}


size_t JazykParser::MultiplicativeContext::getRuleIndex() const {
  return JazykParser::RuleMultiplicative;
}


std::any JazykParser::MultiplicativeContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<JazykVisitor*>(visitor))
    return parserVisitor->visitMultiplicative(this);
  else
    return visitor->visitChildren(this);
}

JazykParser::MultiplicativeContext* JazykParser::multiplicative() {
  MultiplicativeContext *_localctx = _tracker.createInstance<MultiplicativeContext>(_ctx, getState());
  enterRule(_localctx, 32, JazykParser::RuleMultiplicative);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(170);
    unary();
    setState(175);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == JazykParser::KRAT

    || _la == JazykParser::DELENO) {
      setState(171);
      _la = _input->LA(1);
      if (!(_la == JazykParser::KRAT

      || _la == JazykParser::DELENO)) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      setState(172);
      unary();
      setState(177);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- UnaryContext ------------------------------------------------------------------

JazykParser::UnaryContext::UnaryContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* JazykParser::UnaryContext::NE() {
  return getToken(JazykParser::NE, 0);
}

JazykParser::UnaryContext* JazykParser::UnaryContext::unary() {
  return getRuleContext<JazykParser::UnaryContext>(0);
}

tree::TerminalNode* JazykParser::UnaryContext::MINUS() {
  return getToken(JazykParser::MINUS, 0);
}

JazykParser::PrimaryContext* JazykParser::UnaryContext::primary() {
  return getRuleContext<JazykParser::PrimaryContext>(0);
}


size_t JazykParser::UnaryContext::getRuleIndex() const {
  return JazykParser::RuleUnary;
}


std::any JazykParser::UnaryContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<JazykVisitor*>(visitor))
    return parserVisitor->visitUnary(this);
  else
    return visitor->visitChildren(this);
}

JazykParser::UnaryContext* JazykParser::unary() {
  UnaryContext *_localctx = _tracker.createInstance<UnaryContext>(_ctx, getState());
  enterRule(_localctx, 34, JazykParser::RuleUnary);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(183);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case JazykParser::NE: {
        enterOuterAlt(_localctx, 1);
        setState(178);
        match(JazykParser::NE);
        setState(179);
        unary();
        break;
      }

      case JazykParser::MINUS: {
        enterOuterAlt(_localctx, 2);
        setState(180);
        match(JazykParser::MINUS);
        setState(181);
        unary();
        break;
      }

      case JazykParser::PRAVDA:
      case JazykParser::NEPRAVDA:
      case JazykParser::LPAREN:
      case JazykParser::INTEGER:
      case JazykParser::IDENTIFIER: {
        enterOuterAlt(_localctx, 3);
        setState(182);
        primary();
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- PrimaryContext ------------------------------------------------------------------

JazykParser::PrimaryContext::PrimaryContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* JazykParser::PrimaryContext::INTEGER() {
  return getToken(JazykParser::INTEGER, 0);
}

tree::TerminalNode* JazykParser::PrimaryContext::PRAVDA() {
  return getToken(JazykParser::PRAVDA, 0);
}

tree::TerminalNode* JazykParser::PrimaryContext::NEPRAVDA() {
  return getToken(JazykParser::NEPRAVDA, 0);
}

tree::TerminalNode* JazykParser::PrimaryContext::IDENTIFIER() {
  return getToken(JazykParser::IDENTIFIER, 0);
}

tree::TerminalNode* JazykParser::PrimaryContext::LPAREN() {
  return getToken(JazykParser::LPAREN, 0);
}

JazykParser::ExpressionContext* JazykParser::PrimaryContext::expression() {
  return getRuleContext<JazykParser::ExpressionContext>(0);
}

tree::TerminalNode* JazykParser::PrimaryContext::RPAREN() {
  return getToken(JazykParser::RPAREN, 0);
}


size_t JazykParser::PrimaryContext::getRuleIndex() const {
  return JazykParser::RulePrimary;
}


std::any JazykParser::PrimaryContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<JazykVisitor*>(visitor))
    return parserVisitor->visitPrimary(this);
  else
    return visitor->visitChildren(this);
}

JazykParser::PrimaryContext* JazykParser::primary() {
  PrimaryContext *_localctx = _tracker.createInstance<PrimaryContext>(_ctx, getState());
  enterRule(_localctx, 36, JazykParser::RulePrimary);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(193);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case JazykParser::INTEGER: {
        enterOuterAlt(_localctx, 1);
        setState(185);
        match(JazykParser::INTEGER);
        break;
      }

      case JazykParser::PRAVDA: {
        enterOuterAlt(_localctx, 2);
        setState(186);
        match(JazykParser::PRAVDA);
        break;
      }

      case JazykParser::NEPRAVDA: {
        enterOuterAlt(_localctx, 3);
        setState(187);
        match(JazykParser::NEPRAVDA);
        break;
      }

      case JazykParser::IDENTIFIER: {
        enterOuterAlt(_localctx, 4);
        setState(188);
        match(JazykParser::IDENTIFIER);
        break;
      }

      case JazykParser::LPAREN: {
        enterOuterAlt(_localctx, 5);
        setState(189);
        match(JazykParser::LPAREN);
        setState(190);
        expression();
        setState(191);
        match(JazykParser::RPAREN);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- SeparatorsContext ------------------------------------------------------------------

JazykParser::SeparatorsContext::SeparatorsContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<tree::TerminalNode *> JazykParser::SeparatorsContext::NEWLINE() {
  return getTokens(JazykParser::NEWLINE);
}

tree::TerminalNode* JazykParser::SeparatorsContext::NEWLINE(size_t i) {
  return getToken(JazykParser::NEWLINE, i);
}

std::vector<tree::TerminalNode *> JazykParser::SeparatorsContext::SEMICOLON() {
  return getTokens(JazykParser::SEMICOLON);
}

tree::TerminalNode* JazykParser::SeparatorsContext::SEMICOLON(size_t i) {
  return getToken(JazykParser::SEMICOLON, i);
}


size_t JazykParser::SeparatorsContext::getRuleIndex() const {
  return JazykParser::RuleSeparators;
}


std::any JazykParser::SeparatorsContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<JazykVisitor*>(visitor))
    return parserVisitor->visitSeparators(this);
  else
    return visitor->visitChildren(this);
}

JazykParser::SeparatorsContext* JazykParser::separators() {
  SeparatorsContext *_localctx = _tracker.createInstance<SeparatorsContext>(_ctx, getState());
  enterRule(_localctx, 38, JazykParser::RuleSeparators);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(196); 
    _errHandler->sync(this);
    alt = 1;
    do {
      switch (alt) {
        case 1: {
              setState(195);
              _la = _input->LA(1);
              if (!(_la == JazykParser::SEMICOLON

              || _la == JazykParser::NEWLINE)) {
              _errHandler->recoverInline(this);
              }
              else {
                _errHandler->reportMatch(this);
                consume();
              }
              break;
            }

      default:
        throw NoViableAltException(this);
      }
      setState(198); 
      _errHandler->sync(this);
      alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 17, _ctx);
    } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

void JazykParser::initialize() {
#if ANTLR4_USE_THREAD_LOCAL_CACHE
  jazykParserInitialize();
#else
  ::antlr4::internal::call_once(jazykParserOnceFlag, jazykParserInitialize);
#endif
}
