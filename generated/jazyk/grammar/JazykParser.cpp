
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
      "type", "assignment", "ifStatement", "whileStatement", "forStatement", 
      "repeatUntilStatement", "switchStatement", "caseClause", "statementList", 
      "readStatement", "writeStatement", "procedureDeclaration", "procedureCall", 
      "expression", "logicalOr", "logicalAnd", "comparison", "additive", 
      "multiplicative", "unary", "primary", "separators"
    },
    std::vector<std::string>{
      "", "'procedura'", "'zavolej'", "'celo\\u010D\\u00EDseln\\u00E1'", 
      "'logick\\u00E1'", "'prom\\u011Bnn\\u00E1'", "'konstanta'", "'pokud'", 
      "'pak'", "'jinak'", "'dokud'", "'pro'", "'od'", "'do'", "'d\\u011Blej'", 
      "'konec'", "'opakuj'", "'vyber'", "'pripad'", "':'", "'p\\u0159e\\u010Dti'", 
      "'vypi\\u0161'", "'pravda'", "'nepravda'", "'je v\\u011Bt\\u0161\\u00ED nebo rovno'", 
      "'je men\\u0161\\u00ED nebo rovno'", "'je v\\u011Bt\\u0161\\u00ED ne\\u017E'", 
      "'je men\\u0161\\u00ED ne\\u017E'", "'je rovno'", "'nen\\u00ED rovno'", 
      "'plus'", "", "'kr\\u00E1t'", "'d\\u011Bleno'", "'nebo'", "'ne'", 
      "'a'", "'je'", "'('", "')'", "';'"
    },
    std::vector<std::string>{
      "", "PROCEDURA", "ZAVOLEJ", "CELOCISSELNA", "LOGICKA", "PROMENNA", 
      "KONSTANTA", "POKUD", "PAK", "JINAK", "DOKUD", "PRO", "OD", "DO", 
      "DELEJ", "KONEC", "OPAKUJ", "VYBER", "PRIPAD", "DVOJBODKA", "PRECTI", 
      "VYPIS", "PRAVDA", "NEPRAVDA", "JE_VETSI_NEBO_ROVNO", "JE_MENSI_NEBO_ROVNO", 
      "JE_VETSI_NEZ", "JE_MENSI_NEZ", "JE_ROVNO", "NENI_ROVNO", "PLUS", 
      "MINUS", "KRAT", "DELENO", "NEBO", "NE", "A", "JE", "LPAREN", "RPAREN", 
      "SEMICOLON", "INTEGER", "IDENTIFIER", "COMMENT", "NEWLINE", "WS"
    }
  );
  static const int32_t serializedATNSegment[] = {
  	4,1,45,307,2,0,7,0,2,1,7,1,2,2,7,2,2,3,7,3,2,4,7,4,2,5,7,5,2,6,7,6,2,
  	7,7,7,2,8,7,8,2,9,7,9,2,10,7,10,2,11,7,11,2,12,7,12,2,13,7,13,2,14,7,
  	14,2,15,7,15,2,16,7,16,2,17,7,17,2,18,7,18,2,19,7,19,2,20,7,20,2,21,7,
  	21,2,22,7,22,2,23,7,23,2,24,7,24,2,25,7,25,1,0,5,0,54,8,0,10,0,12,0,57,
  	9,0,1,0,1,0,5,0,61,8,0,10,0,12,0,64,9,0,5,0,66,8,0,10,0,12,0,69,9,0,1,
  	0,1,0,5,0,73,8,0,10,0,12,0,76,9,0,5,0,78,8,0,10,0,12,0,81,9,0,1,0,1,0,
  	1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,3,1,96,8,1,1,2,1,2,1,2,1,
  	2,1,2,1,2,1,3,1,3,1,3,1,3,1,3,1,3,1,4,1,4,1,5,1,5,1,5,1,5,1,6,1,6,1,6,
  	1,6,5,6,120,8,6,10,6,12,6,123,9,6,1,6,1,6,1,6,5,6,128,8,6,10,6,12,6,131,
  	9,6,1,6,3,6,134,8,6,1,6,1,6,1,7,1,7,1,7,1,7,5,7,142,8,7,10,7,12,7,145,
  	9,7,1,7,1,7,1,7,1,8,1,8,1,8,1,8,1,8,1,8,1,8,1,8,5,8,158,8,8,10,8,12,8,
  	161,9,8,1,8,1,8,1,8,1,9,1,9,5,9,168,8,9,10,9,12,9,171,9,9,1,9,1,9,1,9,
  	1,9,1,10,1,10,1,10,5,10,180,8,10,10,10,12,10,183,9,10,1,10,4,10,186,8,
  	10,11,10,12,10,187,1,10,1,10,1,10,5,10,193,8,10,10,10,12,10,196,9,10,
  	1,10,3,10,199,8,10,1,10,1,10,1,11,1,11,1,11,1,11,5,11,207,8,11,10,11,
  	12,11,210,9,11,1,11,1,11,1,12,1,12,5,12,216,8,12,10,12,12,12,219,9,12,
  	5,12,221,8,12,10,12,12,12,224,9,12,1,13,1,13,1,13,1,14,1,14,1,14,1,15,
  	1,15,1,15,5,15,235,8,15,10,15,12,15,238,9,15,1,15,1,15,1,15,1,16,1,16,
  	1,16,1,17,1,17,1,18,1,18,1,18,5,18,251,8,18,10,18,12,18,254,9,18,1,19,
  	1,19,1,19,5,19,259,8,19,10,19,12,19,262,9,19,1,20,1,20,1,20,3,20,267,
  	8,20,1,21,1,21,1,21,5,21,272,8,21,10,21,12,21,275,9,21,1,22,1,22,1,22,
  	5,22,280,8,22,10,22,12,22,283,9,22,1,23,1,23,1,23,1,23,1,23,3,23,290,
  	8,23,1,24,1,24,1,24,1,24,1,24,1,24,1,24,1,24,3,24,300,8,24,1,25,4,25,
  	303,8,25,11,25,12,25,304,1,25,0,0,26,0,2,4,6,8,10,12,14,16,18,20,22,24,
  	26,28,30,32,34,36,38,40,42,44,46,48,50,0,5,1,0,3,4,1,0,24,29,1,0,30,31,
  	1,0,32,33,2,0,40,40,44,44,321,0,55,1,0,0,0,2,95,1,0,0,0,4,97,1,0,0,0,
  	6,103,1,0,0,0,8,109,1,0,0,0,10,111,1,0,0,0,12,115,1,0,0,0,14,137,1,0,
  	0,0,16,149,1,0,0,0,18,165,1,0,0,0,20,176,1,0,0,0,22,202,1,0,0,0,24,222,
  	1,0,0,0,26,225,1,0,0,0,28,228,1,0,0,0,30,231,1,0,0,0,32,242,1,0,0,0,34,
  	245,1,0,0,0,36,247,1,0,0,0,38,255,1,0,0,0,40,263,1,0,0,0,42,268,1,0,0,
  	0,44,276,1,0,0,0,46,289,1,0,0,0,48,299,1,0,0,0,50,302,1,0,0,0,52,54,3,
  	50,25,0,53,52,1,0,0,0,54,57,1,0,0,0,55,53,1,0,0,0,55,56,1,0,0,0,56,67,
  	1,0,0,0,57,55,1,0,0,0,58,62,3,30,15,0,59,61,3,50,25,0,60,59,1,0,0,0,61,
  	64,1,0,0,0,62,60,1,0,0,0,62,63,1,0,0,0,63,66,1,0,0,0,64,62,1,0,0,0,65,
  	58,1,0,0,0,66,69,1,0,0,0,67,65,1,0,0,0,67,68,1,0,0,0,68,79,1,0,0,0,69,
  	67,1,0,0,0,70,74,3,2,1,0,71,73,3,50,25,0,72,71,1,0,0,0,73,76,1,0,0,0,
  	74,72,1,0,0,0,74,75,1,0,0,0,75,78,1,0,0,0,76,74,1,0,0,0,77,70,1,0,0,0,
  	78,81,1,0,0,0,79,77,1,0,0,0,79,80,1,0,0,0,80,82,1,0,0,0,81,79,1,0,0,0,
  	82,83,5,0,0,1,83,1,1,0,0,0,84,96,3,4,2,0,85,96,3,6,3,0,86,96,3,10,5,0,
  	87,96,3,12,6,0,88,96,3,14,7,0,89,96,3,16,8,0,90,96,3,18,9,0,91,96,3,20,
  	10,0,92,96,3,26,13,0,93,96,3,28,14,0,94,96,3,32,16,0,95,84,1,0,0,0,95,
  	85,1,0,0,0,95,86,1,0,0,0,95,87,1,0,0,0,95,88,1,0,0,0,95,89,1,0,0,0,95,
  	90,1,0,0,0,95,91,1,0,0,0,95,92,1,0,0,0,95,93,1,0,0,0,95,94,1,0,0,0,96,
  	3,1,0,0,0,97,98,3,8,4,0,98,99,5,5,0,0,99,100,5,42,0,0,100,101,5,37,0,
  	0,101,102,3,34,17,0,102,5,1,0,0,0,103,104,3,8,4,0,104,105,5,6,0,0,105,
  	106,5,42,0,0,106,107,5,37,0,0,107,108,3,34,17,0,108,7,1,0,0,0,109,110,
  	7,0,0,0,110,9,1,0,0,0,111,112,5,42,0,0,112,113,5,37,0,0,113,114,3,34,
  	17,0,114,11,1,0,0,0,115,116,5,7,0,0,116,117,3,34,17,0,117,121,5,8,0,0,
  	118,120,3,50,25,0,119,118,1,0,0,0,120,123,1,0,0,0,121,119,1,0,0,0,121,
  	122,1,0,0,0,122,124,1,0,0,0,123,121,1,0,0,0,124,133,3,24,12,0,125,129,
  	5,9,0,0,126,128,3,50,25,0,127,126,1,0,0,0,128,131,1,0,0,0,129,127,1,0,
  	0,0,129,130,1,0,0,0,130,132,1,0,0,0,131,129,1,0,0,0,132,134,3,24,12,0,
  	133,125,1,0,0,0,133,134,1,0,0,0,134,135,1,0,0,0,135,136,5,15,0,0,136,
  	13,1,0,0,0,137,138,5,10,0,0,138,139,3,34,17,0,139,143,5,14,0,0,140,142,
  	3,50,25,0,141,140,1,0,0,0,142,145,1,0,0,0,143,141,1,0,0,0,143,144,1,0,
  	0,0,144,146,1,0,0,0,145,143,1,0,0,0,146,147,3,24,12,0,147,148,5,15,0,
  	0,148,15,1,0,0,0,149,150,5,11,0,0,150,151,5,42,0,0,151,152,5,12,0,0,152,
  	153,3,34,17,0,153,154,5,13,0,0,154,155,3,34,17,0,155,159,5,14,0,0,156,
  	158,3,50,25,0,157,156,1,0,0,0,158,161,1,0,0,0,159,157,1,0,0,0,159,160,
  	1,0,0,0,160,162,1,0,0,0,161,159,1,0,0,0,162,163,3,24,12,0,163,164,5,15,
  	0,0,164,17,1,0,0,0,165,169,5,16,0,0,166,168,3,50,25,0,167,166,1,0,0,0,
  	168,171,1,0,0,0,169,167,1,0,0,0,169,170,1,0,0,0,170,172,1,0,0,0,171,169,
  	1,0,0,0,172,173,3,24,12,0,173,174,5,10,0,0,174,175,3,34,17,0,175,19,1,
  	0,0,0,176,177,5,17,0,0,177,181,3,34,17,0,178,180,3,50,25,0,179,178,1,
  	0,0,0,180,183,1,0,0,0,181,179,1,0,0,0,181,182,1,0,0,0,182,185,1,0,0,0,
  	183,181,1,0,0,0,184,186,3,22,11,0,185,184,1,0,0,0,186,187,1,0,0,0,187,
  	185,1,0,0,0,187,188,1,0,0,0,188,198,1,0,0,0,189,190,5,9,0,0,190,194,5,
  	19,0,0,191,193,3,50,25,0,192,191,1,0,0,0,193,196,1,0,0,0,194,192,1,0,
  	0,0,194,195,1,0,0,0,195,197,1,0,0,0,196,194,1,0,0,0,197,199,3,24,12,0,
  	198,189,1,0,0,0,198,199,1,0,0,0,199,200,1,0,0,0,200,201,5,15,0,0,201,
  	21,1,0,0,0,202,203,5,18,0,0,203,204,5,41,0,0,204,208,5,19,0,0,205,207,
  	3,50,25,0,206,205,1,0,0,0,207,210,1,0,0,0,208,206,1,0,0,0,208,209,1,0,
  	0,0,209,211,1,0,0,0,210,208,1,0,0,0,211,212,3,24,12,0,212,23,1,0,0,0,
  	213,217,3,2,1,0,214,216,3,50,25,0,215,214,1,0,0,0,216,219,1,0,0,0,217,
  	215,1,0,0,0,217,218,1,0,0,0,218,221,1,0,0,0,219,217,1,0,0,0,220,213,1,
  	0,0,0,221,224,1,0,0,0,222,220,1,0,0,0,222,223,1,0,0,0,223,25,1,0,0,0,
  	224,222,1,0,0,0,225,226,5,20,0,0,226,227,5,42,0,0,227,27,1,0,0,0,228,
  	229,5,21,0,0,229,230,3,34,17,0,230,29,1,0,0,0,231,232,5,1,0,0,232,236,
  	5,42,0,0,233,235,3,50,25,0,234,233,1,0,0,0,235,238,1,0,0,0,236,234,1,
  	0,0,0,236,237,1,0,0,0,237,239,1,0,0,0,238,236,1,0,0,0,239,240,3,24,12,
  	0,240,241,5,15,0,0,241,31,1,0,0,0,242,243,5,2,0,0,243,244,5,42,0,0,244,
  	33,1,0,0,0,245,246,3,36,18,0,246,35,1,0,0,0,247,252,3,38,19,0,248,249,
  	5,34,0,0,249,251,3,38,19,0,250,248,1,0,0,0,251,254,1,0,0,0,252,250,1,
  	0,0,0,252,253,1,0,0,0,253,37,1,0,0,0,254,252,1,0,0,0,255,260,3,40,20,
  	0,256,257,5,36,0,0,257,259,3,40,20,0,258,256,1,0,0,0,259,262,1,0,0,0,
  	260,258,1,0,0,0,260,261,1,0,0,0,261,39,1,0,0,0,262,260,1,0,0,0,263,266,
  	3,42,21,0,264,265,7,1,0,0,265,267,3,42,21,0,266,264,1,0,0,0,266,267,1,
  	0,0,0,267,41,1,0,0,0,268,273,3,44,22,0,269,270,7,2,0,0,270,272,3,44,22,
  	0,271,269,1,0,0,0,272,275,1,0,0,0,273,271,1,0,0,0,273,274,1,0,0,0,274,
  	43,1,0,0,0,275,273,1,0,0,0,276,281,3,46,23,0,277,278,7,3,0,0,278,280,
  	3,46,23,0,279,277,1,0,0,0,280,283,1,0,0,0,281,279,1,0,0,0,281,282,1,0,
  	0,0,282,45,1,0,0,0,283,281,1,0,0,0,284,285,5,35,0,0,285,290,3,46,23,0,
  	286,287,5,31,0,0,287,290,3,46,23,0,288,290,3,48,24,0,289,284,1,0,0,0,
  	289,286,1,0,0,0,289,288,1,0,0,0,290,47,1,0,0,0,291,300,5,41,0,0,292,300,
  	5,22,0,0,293,300,5,23,0,0,294,300,5,42,0,0,295,296,5,38,0,0,296,297,3,
  	34,17,0,297,298,5,39,0,0,298,300,1,0,0,0,299,291,1,0,0,0,299,292,1,0,
  	0,0,299,293,1,0,0,0,299,294,1,0,0,0,299,295,1,0,0,0,300,49,1,0,0,0,301,
  	303,7,4,0,0,302,301,1,0,0,0,303,304,1,0,0,0,304,302,1,0,0,0,304,305,1,
  	0,0,0,305,51,1,0,0,0,28,55,62,67,74,79,95,121,129,133,143,159,169,181,
  	187,194,198,208,217,222,236,252,260,266,273,281,289,299,304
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

std::vector<JazykParser::ProcedureDeclarationContext *> JazykParser::ProgramContext::procedureDeclaration() {
  return getRuleContexts<JazykParser::ProcedureDeclarationContext>();
}

JazykParser::ProcedureDeclarationContext* JazykParser::ProgramContext::procedureDeclaration(size_t i) {
  return getRuleContext<JazykParser::ProcedureDeclarationContext>(i);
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
    setState(55);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == JazykParser::SEMICOLON

    || _la == JazykParser::NEWLINE) {
      setState(52);
      separators();
      setState(57);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(67);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == JazykParser::PROCEDURA) {
      setState(58);
      procedureDeclaration();
      setState(62);
      _errHandler->sync(this);
      _la = _input->LA(1);
      while (_la == JazykParser::SEMICOLON

      || _la == JazykParser::NEWLINE) {
        setState(59);
        separators();
        setState(64);
        _errHandler->sync(this);
        _la = _input->LA(1);
      }
      setState(69);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(79);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & 4398049856668) != 0)) {
      setState(70);
      statement();
      setState(74);
      _errHandler->sync(this);
      _la = _input->LA(1);
      while (_la == JazykParser::SEMICOLON

      || _la == JazykParser::NEWLINE) {
        setState(71);
        separators();
        setState(76);
        _errHandler->sync(this);
        _la = _input->LA(1);
      }
      setState(81);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(82);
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

JazykParser::ForStatementContext* JazykParser::StatementContext::forStatement() {
  return getRuleContext<JazykParser::ForStatementContext>(0);
}

JazykParser::RepeatUntilStatementContext* JazykParser::StatementContext::repeatUntilStatement() {
  return getRuleContext<JazykParser::RepeatUntilStatementContext>(0);
}

JazykParser::SwitchStatementContext* JazykParser::StatementContext::switchStatement() {
  return getRuleContext<JazykParser::SwitchStatementContext>(0);
}

JazykParser::ReadStatementContext* JazykParser::StatementContext::readStatement() {
  return getRuleContext<JazykParser::ReadStatementContext>(0);
}

JazykParser::WriteStatementContext* JazykParser::StatementContext::writeStatement() {
  return getRuleContext<JazykParser::WriteStatementContext>(0);
}

JazykParser::ProcedureCallContext* JazykParser::StatementContext::procedureCall() {
  return getRuleContext<JazykParser::ProcedureCallContext>(0);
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
    setState(95);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 5, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(84);
      variableDeclaration();
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(85);
      constantDeclaration();
      break;
    }

    case 3: {
      enterOuterAlt(_localctx, 3);
      setState(86);
      assignment();
      break;
    }

    case 4: {
      enterOuterAlt(_localctx, 4);
      setState(87);
      ifStatement();
      break;
    }

    case 5: {
      enterOuterAlt(_localctx, 5);
      setState(88);
      whileStatement();
      break;
    }

    case 6: {
      enterOuterAlt(_localctx, 6);
      setState(89);
      forStatement();
      break;
    }

    case 7: {
      enterOuterAlt(_localctx, 7);
      setState(90);
      repeatUntilStatement();
      break;
    }

    case 8: {
      enterOuterAlt(_localctx, 8);
      setState(91);
      switchStatement();
      break;
    }

    case 9: {
      enterOuterAlt(_localctx, 9);
      setState(92);
      readStatement();
      break;
    }

    case 10: {
      enterOuterAlt(_localctx, 10);
      setState(93);
      writeStatement();
      break;
    }

    case 11: {
      enterOuterAlt(_localctx, 11);
      setState(94);
      procedureCall();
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
    setState(97);
    type();
    setState(98);
    match(JazykParser::PROMENNA);
    setState(99);
    match(JazykParser::IDENTIFIER);
    setState(100);
    match(JazykParser::JE);
    setState(101);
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
    setState(103);
    type();
    setState(104);
    match(JazykParser::KONSTANTA);
    setState(105);
    match(JazykParser::IDENTIFIER);
    setState(106);
    match(JazykParser::JE);
    setState(107);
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
    setState(109);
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
    setState(111);
    match(JazykParser::IDENTIFIER);
    setState(112);
    match(JazykParser::JE);
    setState(113);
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
    setState(115);
    match(JazykParser::POKUD);
    setState(116);
    expression();
    setState(117);
    match(JazykParser::PAK);
    setState(121);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == JazykParser::SEMICOLON

    || _la == JazykParser::NEWLINE) {
      setState(118);
      separators();
      setState(123);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(124);
    statementList();
    setState(133);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == JazykParser::JINAK) {
      setState(125);
      match(JazykParser::JINAK);
      setState(129);
      _errHandler->sync(this);
      _la = _input->LA(1);
      while (_la == JazykParser::SEMICOLON

      || _la == JazykParser::NEWLINE) {
        setState(126);
        separators();
        setState(131);
        _errHandler->sync(this);
        _la = _input->LA(1);
      }
      setState(132);
      statementList();
    }
    setState(135);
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
    setState(137);
    match(JazykParser::DOKUD);
    setState(138);
    expression();
    setState(139);
    match(JazykParser::DELEJ);
    setState(143);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == JazykParser::SEMICOLON

    || _la == JazykParser::NEWLINE) {
      setState(140);
      separators();
      setState(145);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(146);
    statementList();
    setState(147);
    match(JazykParser::KONEC);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ForStatementContext ------------------------------------------------------------------

JazykParser::ForStatementContext::ForStatementContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* JazykParser::ForStatementContext::PRO() {
  return getToken(JazykParser::PRO, 0);
}

tree::TerminalNode* JazykParser::ForStatementContext::IDENTIFIER() {
  return getToken(JazykParser::IDENTIFIER, 0);
}

tree::TerminalNode* JazykParser::ForStatementContext::OD() {
  return getToken(JazykParser::OD, 0);
}

std::vector<JazykParser::ExpressionContext *> JazykParser::ForStatementContext::expression() {
  return getRuleContexts<JazykParser::ExpressionContext>();
}

JazykParser::ExpressionContext* JazykParser::ForStatementContext::expression(size_t i) {
  return getRuleContext<JazykParser::ExpressionContext>(i);
}

tree::TerminalNode* JazykParser::ForStatementContext::DO() {
  return getToken(JazykParser::DO, 0);
}

tree::TerminalNode* JazykParser::ForStatementContext::DELEJ() {
  return getToken(JazykParser::DELEJ, 0);
}

JazykParser::StatementListContext* JazykParser::ForStatementContext::statementList() {
  return getRuleContext<JazykParser::StatementListContext>(0);
}

tree::TerminalNode* JazykParser::ForStatementContext::KONEC() {
  return getToken(JazykParser::KONEC, 0);
}

std::vector<JazykParser::SeparatorsContext *> JazykParser::ForStatementContext::separators() {
  return getRuleContexts<JazykParser::SeparatorsContext>();
}

JazykParser::SeparatorsContext* JazykParser::ForStatementContext::separators(size_t i) {
  return getRuleContext<JazykParser::SeparatorsContext>(i);
}


size_t JazykParser::ForStatementContext::getRuleIndex() const {
  return JazykParser::RuleForStatement;
}


std::any JazykParser::ForStatementContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<JazykVisitor*>(visitor))
    return parserVisitor->visitForStatement(this);
  else
    return visitor->visitChildren(this);
}

JazykParser::ForStatementContext* JazykParser::forStatement() {
  ForStatementContext *_localctx = _tracker.createInstance<ForStatementContext>(_ctx, getState());
  enterRule(_localctx, 16, JazykParser::RuleForStatement);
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
    match(JazykParser::PRO);
    setState(150);
    match(JazykParser::IDENTIFIER);
    setState(151);
    match(JazykParser::OD);
    setState(152);
    expression();
    setState(153);
    match(JazykParser::DO);
    setState(154);
    expression();
    setState(155);
    match(JazykParser::DELEJ);
    setState(159);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == JazykParser::SEMICOLON

    || _la == JazykParser::NEWLINE) {
      setState(156);
      separators();
      setState(161);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(162);
    statementList();
    setState(163);
    match(JazykParser::KONEC);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- RepeatUntilStatementContext ------------------------------------------------------------------

JazykParser::RepeatUntilStatementContext::RepeatUntilStatementContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* JazykParser::RepeatUntilStatementContext::OPAKUJ() {
  return getToken(JazykParser::OPAKUJ, 0);
}

JazykParser::StatementListContext* JazykParser::RepeatUntilStatementContext::statementList() {
  return getRuleContext<JazykParser::StatementListContext>(0);
}

tree::TerminalNode* JazykParser::RepeatUntilStatementContext::DOKUD() {
  return getToken(JazykParser::DOKUD, 0);
}

JazykParser::ExpressionContext* JazykParser::RepeatUntilStatementContext::expression() {
  return getRuleContext<JazykParser::ExpressionContext>(0);
}

std::vector<JazykParser::SeparatorsContext *> JazykParser::RepeatUntilStatementContext::separators() {
  return getRuleContexts<JazykParser::SeparatorsContext>();
}

JazykParser::SeparatorsContext* JazykParser::RepeatUntilStatementContext::separators(size_t i) {
  return getRuleContext<JazykParser::SeparatorsContext>(i);
}


size_t JazykParser::RepeatUntilStatementContext::getRuleIndex() const {
  return JazykParser::RuleRepeatUntilStatement;
}


std::any JazykParser::RepeatUntilStatementContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<JazykVisitor*>(visitor))
    return parserVisitor->visitRepeatUntilStatement(this);
  else
    return visitor->visitChildren(this);
}

JazykParser::RepeatUntilStatementContext* JazykParser::repeatUntilStatement() {
  RepeatUntilStatementContext *_localctx = _tracker.createInstance<RepeatUntilStatementContext>(_ctx, getState());
  enterRule(_localctx, 18, JazykParser::RuleRepeatUntilStatement);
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
    setState(165);
    match(JazykParser::OPAKUJ);
    setState(169);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == JazykParser::SEMICOLON

    || _la == JazykParser::NEWLINE) {
      setState(166);
      separators();
      setState(171);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(172);
    statementList();
    setState(173);
    match(JazykParser::DOKUD);
    setState(174);
    expression();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- SwitchStatementContext ------------------------------------------------------------------

JazykParser::SwitchStatementContext::SwitchStatementContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* JazykParser::SwitchStatementContext::VYBER() {
  return getToken(JazykParser::VYBER, 0);
}

JazykParser::ExpressionContext* JazykParser::SwitchStatementContext::expression() {
  return getRuleContext<JazykParser::ExpressionContext>(0);
}

tree::TerminalNode* JazykParser::SwitchStatementContext::KONEC() {
  return getToken(JazykParser::KONEC, 0);
}

std::vector<JazykParser::SeparatorsContext *> JazykParser::SwitchStatementContext::separators() {
  return getRuleContexts<JazykParser::SeparatorsContext>();
}

JazykParser::SeparatorsContext* JazykParser::SwitchStatementContext::separators(size_t i) {
  return getRuleContext<JazykParser::SeparatorsContext>(i);
}

std::vector<JazykParser::CaseClauseContext *> JazykParser::SwitchStatementContext::caseClause() {
  return getRuleContexts<JazykParser::CaseClauseContext>();
}

JazykParser::CaseClauseContext* JazykParser::SwitchStatementContext::caseClause(size_t i) {
  return getRuleContext<JazykParser::CaseClauseContext>(i);
}

tree::TerminalNode* JazykParser::SwitchStatementContext::JINAK() {
  return getToken(JazykParser::JINAK, 0);
}

tree::TerminalNode* JazykParser::SwitchStatementContext::DVOJBODKA() {
  return getToken(JazykParser::DVOJBODKA, 0);
}

JazykParser::StatementListContext* JazykParser::SwitchStatementContext::statementList() {
  return getRuleContext<JazykParser::StatementListContext>(0);
}


size_t JazykParser::SwitchStatementContext::getRuleIndex() const {
  return JazykParser::RuleSwitchStatement;
}


std::any JazykParser::SwitchStatementContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<JazykVisitor*>(visitor))
    return parserVisitor->visitSwitchStatement(this);
  else
    return visitor->visitChildren(this);
}

JazykParser::SwitchStatementContext* JazykParser::switchStatement() {
  SwitchStatementContext *_localctx = _tracker.createInstance<SwitchStatementContext>(_ctx, getState());
  enterRule(_localctx, 20, JazykParser::RuleSwitchStatement);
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
    setState(176);
    match(JazykParser::VYBER);
    setState(177);
    expression();
    setState(181);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == JazykParser::SEMICOLON

    || _la == JazykParser::NEWLINE) {
      setState(178);
      separators();
      setState(183);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(185); 
    _errHandler->sync(this);
    _la = _input->LA(1);
    do {
      setState(184);
      caseClause();
      setState(187); 
      _errHandler->sync(this);
      _la = _input->LA(1);
    } while (_la == JazykParser::PRIPAD);
    setState(198);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == JazykParser::JINAK) {
      setState(189);
      match(JazykParser::JINAK);
      setState(190);
      match(JazykParser::DVOJBODKA);
      setState(194);
      _errHandler->sync(this);
      _la = _input->LA(1);
      while (_la == JazykParser::SEMICOLON

      || _la == JazykParser::NEWLINE) {
        setState(191);
        separators();
        setState(196);
        _errHandler->sync(this);
        _la = _input->LA(1);
      }
      setState(197);
      statementList();
    }
    setState(200);
    match(JazykParser::KONEC);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- CaseClauseContext ------------------------------------------------------------------

JazykParser::CaseClauseContext::CaseClauseContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* JazykParser::CaseClauseContext::PRIPAD() {
  return getToken(JazykParser::PRIPAD, 0);
}

tree::TerminalNode* JazykParser::CaseClauseContext::INTEGER() {
  return getToken(JazykParser::INTEGER, 0);
}

tree::TerminalNode* JazykParser::CaseClauseContext::DVOJBODKA() {
  return getToken(JazykParser::DVOJBODKA, 0);
}

JazykParser::StatementListContext* JazykParser::CaseClauseContext::statementList() {
  return getRuleContext<JazykParser::StatementListContext>(0);
}

std::vector<JazykParser::SeparatorsContext *> JazykParser::CaseClauseContext::separators() {
  return getRuleContexts<JazykParser::SeparatorsContext>();
}

JazykParser::SeparatorsContext* JazykParser::CaseClauseContext::separators(size_t i) {
  return getRuleContext<JazykParser::SeparatorsContext>(i);
}


size_t JazykParser::CaseClauseContext::getRuleIndex() const {
  return JazykParser::RuleCaseClause;
}


std::any JazykParser::CaseClauseContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<JazykVisitor*>(visitor))
    return parserVisitor->visitCaseClause(this);
  else
    return visitor->visitChildren(this);
}

JazykParser::CaseClauseContext* JazykParser::caseClause() {
  CaseClauseContext *_localctx = _tracker.createInstance<CaseClauseContext>(_ctx, getState());
  enterRule(_localctx, 22, JazykParser::RuleCaseClause);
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
    setState(202);
    match(JazykParser::PRIPAD);
    setState(203);
    match(JazykParser::INTEGER);
    setState(204);
    match(JazykParser::DVOJBODKA);
    setState(208);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == JazykParser::SEMICOLON

    || _la == JazykParser::NEWLINE) {
      setState(205);
      separators();
      setState(210);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(211);
    statementList();
   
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
  enterRule(_localctx, 24, JazykParser::RuleStatementList);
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
    setState(222);
    _errHandler->sync(this);
    alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 18, _ctx);
    while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER) {
      if (alt == 1) {
        setState(213);
        statement();
        setState(217);
        _errHandler->sync(this);
        _la = _input->LA(1);
        while (_la == JazykParser::SEMICOLON

        || _la == JazykParser::NEWLINE) {
          setState(214);
          separators();
          setState(219);
          _errHandler->sync(this);
          _la = _input->LA(1);
        } 
      }
      setState(224);
      _errHandler->sync(this);
      alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 18, _ctx);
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
  enterRule(_localctx, 26, JazykParser::RuleReadStatement);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(225);
    match(JazykParser::PRECTI);
    setState(226);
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
  enterRule(_localctx, 28, JazykParser::RuleWriteStatement);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(228);
    match(JazykParser::VYPIS);
    setState(229);
    expression();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ProcedureDeclarationContext ------------------------------------------------------------------

JazykParser::ProcedureDeclarationContext::ProcedureDeclarationContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* JazykParser::ProcedureDeclarationContext::PROCEDURA() {
  return getToken(JazykParser::PROCEDURA, 0);
}

tree::TerminalNode* JazykParser::ProcedureDeclarationContext::IDENTIFIER() {
  return getToken(JazykParser::IDENTIFIER, 0);
}

JazykParser::StatementListContext* JazykParser::ProcedureDeclarationContext::statementList() {
  return getRuleContext<JazykParser::StatementListContext>(0);
}

tree::TerminalNode* JazykParser::ProcedureDeclarationContext::KONEC() {
  return getToken(JazykParser::KONEC, 0);
}

std::vector<JazykParser::SeparatorsContext *> JazykParser::ProcedureDeclarationContext::separators() {
  return getRuleContexts<JazykParser::SeparatorsContext>();
}

JazykParser::SeparatorsContext* JazykParser::ProcedureDeclarationContext::separators(size_t i) {
  return getRuleContext<JazykParser::SeparatorsContext>(i);
}


size_t JazykParser::ProcedureDeclarationContext::getRuleIndex() const {
  return JazykParser::RuleProcedureDeclaration;
}


std::any JazykParser::ProcedureDeclarationContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<JazykVisitor*>(visitor))
    return parserVisitor->visitProcedureDeclaration(this);
  else
    return visitor->visitChildren(this);
}

JazykParser::ProcedureDeclarationContext* JazykParser::procedureDeclaration() {
  ProcedureDeclarationContext *_localctx = _tracker.createInstance<ProcedureDeclarationContext>(_ctx, getState());
  enterRule(_localctx, 30, JazykParser::RuleProcedureDeclaration);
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
    setState(231);
    match(JazykParser::PROCEDURA);
    setState(232);
    match(JazykParser::IDENTIFIER);
    setState(236);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == JazykParser::SEMICOLON

    || _la == JazykParser::NEWLINE) {
      setState(233);
      separators();
      setState(238);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(239);
    statementList();
    setState(240);
    match(JazykParser::KONEC);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ProcedureCallContext ------------------------------------------------------------------

JazykParser::ProcedureCallContext::ProcedureCallContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* JazykParser::ProcedureCallContext::ZAVOLEJ() {
  return getToken(JazykParser::ZAVOLEJ, 0);
}

tree::TerminalNode* JazykParser::ProcedureCallContext::IDENTIFIER() {
  return getToken(JazykParser::IDENTIFIER, 0);
}


size_t JazykParser::ProcedureCallContext::getRuleIndex() const {
  return JazykParser::RuleProcedureCall;
}


std::any JazykParser::ProcedureCallContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<JazykVisitor*>(visitor))
    return parserVisitor->visitProcedureCall(this);
  else
    return visitor->visitChildren(this);
}

JazykParser::ProcedureCallContext* JazykParser::procedureCall() {
  ProcedureCallContext *_localctx = _tracker.createInstance<ProcedureCallContext>(_ctx, getState());
  enterRule(_localctx, 32, JazykParser::RuleProcedureCall);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(242);
    match(JazykParser::ZAVOLEJ);
    setState(243);
    match(JazykParser::IDENTIFIER);
   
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
  enterRule(_localctx, 34, JazykParser::RuleExpression);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(245);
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
  enterRule(_localctx, 36, JazykParser::RuleLogicalOr);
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
    setState(247);
    logicalAnd();
    setState(252);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == JazykParser::NEBO) {
      setState(248);
      match(JazykParser::NEBO);
      setState(249);
      logicalAnd();
      setState(254);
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
  enterRule(_localctx, 38, JazykParser::RuleLogicalAnd);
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
    setState(255);
    comparison();
    setState(260);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == JazykParser::A) {
      setState(256);
      match(JazykParser::A);
      setState(257);
      comparison();
      setState(262);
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
  enterRule(_localctx, 40, JazykParser::RuleComparison);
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
    setState(263);
    additive();
    setState(266);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & 1056964608) != 0)) {
      setState(264);
      _la = _input->LA(1);
      if (!((((_la & ~ 0x3fULL) == 0) &&
        ((1ULL << _la) & 1056964608) != 0))) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      setState(265);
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
  enterRule(_localctx, 42, JazykParser::RuleAdditive);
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
    setState(268);
    multiplicative();
    setState(273);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == JazykParser::PLUS

    || _la == JazykParser::MINUS) {
      setState(269);
      _la = _input->LA(1);
      if (!(_la == JazykParser::PLUS

      || _la == JazykParser::MINUS)) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      setState(270);
      multiplicative();
      setState(275);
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
  enterRule(_localctx, 44, JazykParser::RuleMultiplicative);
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
    setState(276);
    unary();
    setState(281);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == JazykParser::KRAT

    || _la == JazykParser::DELENO) {
      setState(277);
      _la = _input->LA(1);
      if (!(_la == JazykParser::KRAT

      || _la == JazykParser::DELENO)) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      setState(278);
      unary();
      setState(283);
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
  enterRule(_localctx, 46, JazykParser::RuleUnary);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(289);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case JazykParser::NE: {
        enterOuterAlt(_localctx, 1);
        setState(284);
        match(JazykParser::NE);
        setState(285);
        unary();
        break;
      }

      case JazykParser::MINUS: {
        enterOuterAlt(_localctx, 2);
        setState(286);
        match(JazykParser::MINUS);
        setState(287);
        unary();
        break;
      }

      case JazykParser::PRAVDA:
      case JazykParser::NEPRAVDA:
      case JazykParser::LPAREN:
      case JazykParser::INTEGER:
      case JazykParser::IDENTIFIER: {
        enterOuterAlt(_localctx, 3);
        setState(288);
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
  enterRule(_localctx, 48, JazykParser::RulePrimary);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(299);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case JazykParser::INTEGER: {
        enterOuterAlt(_localctx, 1);
        setState(291);
        match(JazykParser::INTEGER);
        break;
      }

      case JazykParser::PRAVDA: {
        enterOuterAlt(_localctx, 2);
        setState(292);
        match(JazykParser::PRAVDA);
        break;
      }

      case JazykParser::NEPRAVDA: {
        enterOuterAlt(_localctx, 3);
        setState(293);
        match(JazykParser::NEPRAVDA);
        break;
      }

      case JazykParser::IDENTIFIER: {
        enterOuterAlt(_localctx, 4);
        setState(294);
        match(JazykParser::IDENTIFIER);
        break;
      }

      case JazykParser::LPAREN: {
        enterOuterAlt(_localctx, 5);
        setState(295);
        match(JazykParser::LPAREN);
        setState(296);
        expression();
        setState(297);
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
  enterRule(_localctx, 50, JazykParser::RuleSeparators);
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
    setState(302); 
    _errHandler->sync(this);
    alt = 1;
    do {
      switch (alt) {
        case 1: {
              setState(301);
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
      setState(304); 
      _errHandler->sync(this);
      alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 27, _ctx);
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
