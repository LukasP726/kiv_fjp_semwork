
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
      "type", "assignment", "multipleAssignment", "ifStatement", "whileStatement", 
      "forStatement", "repeatUntilStatement", "doWhileStatement", "switchStatement", 
      "caseClause", "statementList", "readStatement", "writeStatement", 
      "procedureDeclaration", "procedureCall", "expression", "logicalOr", 
      "logicalAnd", "comparison", "additive", "multiplicative", "unary", 
      "primary", "separators"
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
      "'a'", "'je'", "'('", "')'", "';'", "'\\u003F'", "','"
    },
    std::vector<std::string>{
      "", "PROCEDURA", "ZAVOLEJ", "CELOCISSELNA", "LOGICKA", "PROMENNA", 
      "KONSTANTA", "POKUD", "PAK", "JINAK", "DOKUD", "PRO", "OD", "DO", 
      "DELEJ", "KONEC", "OPAKUJ", "VYBER", "PRIPAD", "DVOJBODKA", "PRECTI", 
      "VYPIS", "PRAVDA", "NEPRAVDA", "JE_VETSI_NEBO_ROVNO", "JE_MENSI_NEBO_ROVNO", 
      "JE_VETSI_NEZ", "JE_MENSI_NEZ", "JE_ROVNO", "NENI_ROVNO", "PLUS", 
      "MINUS", "KRAT", "DELENO", "NEBO", "NE", "A", "JE", "LPAREN", "RPAREN", 
      "SEMICOLON", "QUESTION", "COMMA", "INTEGER", "IDENTIFIER", "COMMENT", 
      "NEWLINE", "WS"
    }
  );
  static const int32_t serializedATNSegment[] = {
  	4,1,47,345,2,0,7,0,2,1,7,1,2,2,7,2,2,3,7,3,2,4,7,4,2,5,7,5,2,6,7,6,2,
  	7,7,7,2,8,7,8,2,9,7,9,2,10,7,10,2,11,7,11,2,12,7,12,2,13,7,13,2,14,7,
  	14,2,15,7,15,2,16,7,16,2,17,7,17,2,18,7,18,2,19,7,19,2,20,7,20,2,21,7,
  	21,2,22,7,22,2,23,7,23,2,24,7,24,2,25,7,25,2,26,7,26,2,27,7,27,1,0,5,
  	0,58,8,0,10,0,12,0,61,9,0,1,0,1,0,5,0,65,8,0,10,0,12,0,68,9,0,5,0,70,
  	8,0,10,0,12,0,73,9,0,1,0,1,0,5,0,77,8,0,10,0,12,0,80,9,0,5,0,82,8,0,10,
  	0,12,0,85,9,0,1,0,1,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
  	1,1,3,1,102,8,1,1,2,1,2,1,2,1,2,1,2,1,2,1,3,1,3,1,3,1,3,1,3,1,3,1,4,1,
  	4,1,5,1,5,1,5,1,5,1,6,1,6,1,6,4,6,125,8,6,11,6,12,6,126,1,6,1,6,1,6,1,
  	6,4,6,133,8,6,11,6,12,6,134,1,7,1,7,1,7,1,7,5,7,141,8,7,10,7,12,7,144,
  	9,7,1,7,1,7,1,7,5,7,149,8,7,10,7,12,7,152,9,7,1,7,3,7,155,8,7,1,7,1,7,
  	1,8,1,8,1,8,1,8,5,8,163,8,8,10,8,12,8,166,9,8,1,8,1,8,1,8,1,9,1,9,1,9,
  	1,9,1,9,1,9,1,9,1,9,5,9,179,8,9,10,9,12,9,182,9,9,1,9,1,9,1,9,1,10,1,
  	10,5,10,189,8,10,10,10,12,10,192,9,10,1,10,1,10,1,10,1,10,1,11,1,11,5,
  	11,200,8,11,10,11,12,11,203,9,11,1,11,1,11,1,11,1,11,1,12,1,12,1,12,5,
  	12,212,8,12,10,12,12,12,215,9,12,1,12,4,12,218,8,12,11,12,12,12,219,1,
  	12,1,12,1,12,5,12,225,8,12,10,12,12,12,228,9,12,1,12,3,12,231,8,12,1,
  	12,1,12,1,13,1,13,1,13,1,13,5,13,239,8,13,10,13,12,13,242,9,13,1,13,1,
  	13,1,14,1,14,5,14,248,8,14,10,14,12,14,251,9,14,5,14,253,8,14,10,14,12,
  	14,256,9,14,1,15,1,15,1,15,1,16,1,16,1,16,1,17,1,17,1,17,5,17,267,8,17,
  	10,17,12,17,270,9,17,1,17,1,17,1,17,1,18,1,18,1,18,1,19,1,19,1,19,1,19,
  	1,19,1,19,3,19,284,8,19,1,20,1,20,1,20,5,20,289,8,20,10,20,12,20,292,
  	9,20,1,21,1,21,1,21,5,21,297,8,21,10,21,12,21,300,9,21,1,22,1,22,1,22,
  	3,22,305,8,22,1,23,1,23,1,23,5,23,310,8,23,10,23,12,23,313,9,23,1,24,
  	1,24,1,24,5,24,318,8,24,10,24,12,24,321,9,24,1,25,1,25,1,25,1,25,1,25,
  	3,25,328,8,25,1,26,1,26,1,26,1,26,1,26,1,26,1,26,1,26,3,26,338,8,26,1,
  	27,4,27,341,8,27,11,27,12,27,342,1,27,0,0,28,0,2,4,6,8,10,12,14,16,18,
  	20,22,24,26,28,30,32,34,36,38,40,42,44,46,48,50,52,54,0,5,1,0,3,4,1,0,
  	24,29,1,0,30,31,1,0,32,33,2,0,40,40,46,46,363,0,59,1,0,0,0,2,101,1,0,
  	0,0,4,103,1,0,0,0,6,109,1,0,0,0,8,115,1,0,0,0,10,117,1,0,0,0,12,121,1,
  	0,0,0,14,136,1,0,0,0,16,158,1,0,0,0,18,170,1,0,0,0,20,186,1,0,0,0,22,
  	197,1,0,0,0,24,208,1,0,0,0,26,234,1,0,0,0,28,254,1,0,0,0,30,257,1,0,0,
  	0,32,260,1,0,0,0,34,263,1,0,0,0,36,274,1,0,0,0,38,277,1,0,0,0,40,285,
  	1,0,0,0,42,293,1,0,0,0,44,301,1,0,0,0,46,306,1,0,0,0,48,314,1,0,0,0,50,
  	327,1,0,0,0,52,337,1,0,0,0,54,340,1,0,0,0,56,58,3,54,27,0,57,56,1,0,0,
  	0,58,61,1,0,0,0,59,57,1,0,0,0,59,60,1,0,0,0,60,71,1,0,0,0,61,59,1,0,0,
  	0,62,66,3,34,17,0,63,65,3,54,27,0,64,63,1,0,0,0,65,68,1,0,0,0,66,64,1,
  	0,0,0,66,67,1,0,0,0,67,70,1,0,0,0,68,66,1,0,0,0,69,62,1,0,0,0,70,73,1,
  	0,0,0,71,69,1,0,0,0,71,72,1,0,0,0,72,83,1,0,0,0,73,71,1,0,0,0,74,78,3,
  	2,1,0,75,77,3,54,27,0,76,75,1,0,0,0,77,80,1,0,0,0,78,76,1,0,0,0,78,79,
  	1,0,0,0,79,82,1,0,0,0,80,78,1,0,0,0,81,74,1,0,0,0,82,85,1,0,0,0,83,81,
  	1,0,0,0,83,84,1,0,0,0,84,86,1,0,0,0,85,83,1,0,0,0,86,87,5,0,0,1,87,1,
  	1,0,0,0,88,102,3,4,2,0,89,102,3,6,3,0,90,102,3,10,5,0,91,102,3,12,6,0,
  	92,102,3,14,7,0,93,102,3,16,8,0,94,102,3,18,9,0,95,102,3,20,10,0,96,102,
  	3,22,11,0,97,102,3,24,12,0,98,102,3,30,15,0,99,102,3,32,16,0,100,102,
  	3,36,18,0,101,88,1,0,0,0,101,89,1,0,0,0,101,90,1,0,0,0,101,91,1,0,0,0,
  	101,92,1,0,0,0,101,93,1,0,0,0,101,94,1,0,0,0,101,95,1,0,0,0,101,96,1,
  	0,0,0,101,97,1,0,0,0,101,98,1,0,0,0,101,99,1,0,0,0,101,100,1,0,0,0,102,
  	3,1,0,0,0,103,104,3,8,4,0,104,105,5,5,0,0,105,106,5,44,0,0,106,107,5,
  	37,0,0,107,108,3,38,19,0,108,5,1,0,0,0,109,110,3,8,4,0,110,111,5,6,0,
  	0,111,112,5,44,0,0,112,113,5,37,0,0,113,114,3,38,19,0,114,7,1,0,0,0,115,
  	116,7,0,0,0,116,9,1,0,0,0,117,118,5,44,0,0,118,119,5,37,0,0,119,120,3,
  	38,19,0,120,11,1,0,0,0,121,124,5,44,0,0,122,123,5,42,0,0,123,125,5,44,
  	0,0,124,122,1,0,0,0,125,126,1,0,0,0,126,124,1,0,0,0,126,127,1,0,0,0,127,
  	128,1,0,0,0,128,129,5,37,0,0,129,132,3,38,19,0,130,131,5,42,0,0,131,133,
  	3,38,19,0,132,130,1,0,0,0,133,134,1,0,0,0,134,132,1,0,0,0,134,135,1,0,
  	0,0,135,13,1,0,0,0,136,137,5,7,0,0,137,138,3,38,19,0,138,142,5,8,0,0,
  	139,141,3,54,27,0,140,139,1,0,0,0,141,144,1,0,0,0,142,140,1,0,0,0,142,
  	143,1,0,0,0,143,145,1,0,0,0,144,142,1,0,0,0,145,154,3,28,14,0,146,150,
  	5,9,0,0,147,149,3,54,27,0,148,147,1,0,0,0,149,152,1,0,0,0,150,148,1,0,
  	0,0,150,151,1,0,0,0,151,153,1,0,0,0,152,150,1,0,0,0,153,155,3,28,14,0,
  	154,146,1,0,0,0,154,155,1,0,0,0,155,156,1,0,0,0,156,157,5,15,0,0,157,
  	15,1,0,0,0,158,159,5,10,0,0,159,160,3,38,19,0,160,164,5,14,0,0,161,163,
  	3,54,27,0,162,161,1,0,0,0,163,166,1,0,0,0,164,162,1,0,0,0,164,165,1,0,
  	0,0,165,167,1,0,0,0,166,164,1,0,0,0,167,168,3,28,14,0,168,169,5,15,0,
  	0,169,17,1,0,0,0,170,171,5,11,0,0,171,172,5,44,0,0,172,173,5,12,0,0,173,
  	174,3,38,19,0,174,175,5,13,0,0,175,176,3,38,19,0,176,180,5,14,0,0,177,
  	179,3,54,27,0,178,177,1,0,0,0,179,182,1,0,0,0,180,178,1,0,0,0,180,181,
  	1,0,0,0,181,183,1,0,0,0,182,180,1,0,0,0,183,184,3,28,14,0,184,185,5,15,
  	0,0,185,19,1,0,0,0,186,190,5,16,0,0,187,189,3,54,27,0,188,187,1,0,0,0,
  	189,192,1,0,0,0,190,188,1,0,0,0,190,191,1,0,0,0,191,193,1,0,0,0,192,190,
  	1,0,0,0,193,194,3,28,14,0,194,195,5,10,0,0,195,196,3,38,19,0,196,21,1,
  	0,0,0,197,201,5,14,0,0,198,200,3,54,27,0,199,198,1,0,0,0,200,203,1,0,
  	0,0,201,199,1,0,0,0,201,202,1,0,0,0,202,204,1,0,0,0,203,201,1,0,0,0,204,
  	205,3,28,14,0,205,206,5,10,0,0,206,207,3,38,19,0,207,23,1,0,0,0,208,209,
  	5,17,0,0,209,213,3,38,19,0,210,212,3,54,27,0,211,210,1,0,0,0,212,215,
  	1,0,0,0,213,211,1,0,0,0,213,214,1,0,0,0,214,217,1,0,0,0,215,213,1,0,0,
  	0,216,218,3,26,13,0,217,216,1,0,0,0,218,219,1,0,0,0,219,217,1,0,0,0,219,
  	220,1,0,0,0,220,230,1,0,0,0,221,222,5,9,0,0,222,226,5,19,0,0,223,225,
  	3,54,27,0,224,223,1,0,0,0,225,228,1,0,0,0,226,224,1,0,0,0,226,227,1,0,
  	0,0,227,229,1,0,0,0,228,226,1,0,0,0,229,231,3,28,14,0,230,221,1,0,0,0,
  	230,231,1,0,0,0,231,232,1,0,0,0,232,233,5,15,0,0,233,25,1,0,0,0,234,235,
  	5,18,0,0,235,236,5,43,0,0,236,240,5,19,0,0,237,239,3,54,27,0,238,237,
  	1,0,0,0,239,242,1,0,0,0,240,238,1,0,0,0,240,241,1,0,0,0,241,243,1,0,0,
  	0,242,240,1,0,0,0,243,244,3,28,14,0,244,27,1,0,0,0,245,249,3,2,1,0,246,
  	248,3,54,27,0,247,246,1,0,0,0,248,251,1,0,0,0,249,247,1,0,0,0,249,250,
  	1,0,0,0,250,253,1,0,0,0,251,249,1,0,0,0,252,245,1,0,0,0,253,256,1,0,0,
  	0,254,252,1,0,0,0,254,255,1,0,0,0,255,29,1,0,0,0,256,254,1,0,0,0,257,
  	258,5,20,0,0,258,259,5,44,0,0,259,31,1,0,0,0,260,261,5,21,0,0,261,262,
  	3,38,19,0,262,33,1,0,0,0,263,264,5,1,0,0,264,268,5,44,0,0,265,267,3,54,
  	27,0,266,265,1,0,0,0,267,270,1,0,0,0,268,266,1,0,0,0,268,269,1,0,0,0,
  	269,271,1,0,0,0,270,268,1,0,0,0,271,272,3,28,14,0,272,273,5,15,0,0,273,
  	35,1,0,0,0,274,275,5,2,0,0,275,276,5,44,0,0,276,37,1,0,0,0,277,283,3,
  	40,20,0,278,279,5,41,0,0,279,280,3,38,19,0,280,281,5,19,0,0,281,282,3,
  	38,19,0,282,284,1,0,0,0,283,278,1,0,0,0,283,284,1,0,0,0,284,39,1,0,0,
  	0,285,290,3,42,21,0,286,287,5,34,0,0,287,289,3,42,21,0,288,286,1,0,0,
  	0,289,292,1,0,0,0,290,288,1,0,0,0,290,291,1,0,0,0,291,41,1,0,0,0,292,
  	290,1,0,0,0,293,298,3,44,22,0,294,295,5,36,0,0,295,297,3,44,22,0,296,
  	294,1,0,0,0,297,300,1,0,0,0,298,296,1,0,0,0,298,299,1,0,0,0,299,43,1,
  	0,0,0,300,298,1,0,0,0,301,304,3,46,23,0,302,303,7,1,0,0,303,305,3,46,
  	23,0,304,302,1,0,0,0,304,305,1,0,0,0,305,45,1,0,0,0,306,311,3,48,24,0,
  	307,308,7,2,0,0,308,310,3,48,24,0,309,307,1,0,0,0,310,313,1,0,0,0,311,
  	309,1,0,0,0,311,312,1,0,0,0,312,47,1,0,0,0,313,311,1,0,0,0,314,319,3,
  	50,25,0,315,316,7,3,0,0,316,318,3,50,25,0,317,315,1,0,0,0,318,321,1,0,
  	0,0,319,317,1,0,0,0,319,320,1,0,0,0,320,49,1,0,0,0,321,319,1,0,0,0,322,
  	323,5,35,0,0,323,328,3,50,25,0,324,325,5,31,0,0,325,328,3,50,25,0,326,
  	328,3,52,26,0,327,322,1,0,0,0,327,324,1,0,0,0,327,326,1,0,0,0,328,51,
  	1,0,0,0,329,338,5,43,0,0,330,338,5,22,0,0,331,338,5,23,0,0,332,338,5,
  	44,0,0,333,334,5,38,0,0,334,335,3,38,19,0,335,336,5,39,0,0,336,338,1,
  	0,0,0,337,329,1,0,0,0,337,330,1,0,0,0,337,331,1,0,0,0,337,332,1,0,0,0,
  	337,333,1,0,0,0,338,53,1,0,0,0,339,341,7,4,0,0,340,339,1,0,0,0,341,342,
  	1,0,0,0,342,340,1,0,0,0,342,343,1,0,0,0,343,55,1,0,0,0,32,59,66,71,78,
  	83,101,126,134,142,150,154,164,180,190,201,213,219,226,230,240,249,254,
  	268,283,290,298,304,311,319,327,337,342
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
    setState(59);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == JazykParser::SEMICOLON

    || _la == JazykParser::NEWLINE) {
      setState(56);
      separators();
      setState(61);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(71);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == JazykParser::PROCEDURA) {
      setState(62);
      procedureDeclaration();
      setState(66);
      _errHandler->sync(this);
      _la = _input->LA(1);
      while (_la == JazykParser::SEMICOLON

      || _la == JazykParser::NEWLINE) {
        setState(63);
        separators();
        setState(68);
        _errHandler->sync(this);
        _la = _input->LA(1);
      }
      setState(73);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(83);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & 17592189406364) != 0)) {
      setState(74);
      statement();
      setState(78);
      _errHandler->sync(this);
      _la = _input->LA(1);
      while (_la == JazykParser::SEMICOLON

      || _la == JazykParser::NEWLINE) {
        setState(75);
        separators();
        setState(80);
        _errHandler->sync(this);
        _la = _input->LA(1);
      }
      setState(85);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(86);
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

JazykParser::MultipleAssignmentContext* JazykParser::StatementContext::multipleAssignment() {
  return getRuleContext<JazykParser::MultipleAssignmentContext>(0);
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

JazykParser::DoWhileStatementContext* JazykParser::StatementContext::doWhileStatement() {
  return getRuleContext<JazykParser::DoWhileStatementContext>(0);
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
    setState(101);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 5, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(88);
      variableDeclaration();
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(89);
      constantDeclaration();
      break;
    }

    case 3: {
      enterOuterAlt(_localctx, 3);
      setState(90);
      assignment();
      break;
    }

    case 4: {
      enterOuterAlt(_localctx, 4);
      setState(91);
      multipleAssignment();
      break;
    }

    case 5: {
      enterOuterAlt(_localctx, 5);
      setState(92);
      ifStatement();
      break;
    }

    case 6: {
      enterOuterAlt(_localctx, 6);
      setState(93);
      whileStatement();
      break;
    }

    case 7: {
      enterOuterAlt(_localctx, 7);
      setState(94);
      forStatement();
      break;
    }

    case 8: {
      enterOuterAlt(_localctx, 8);
      setState(95);
      repeatUntilStatement();
      break;
    }

    case 9: {
      enterOuterAlt(_localctx, 9);
      setState(96);
      doWhileStatement();
      break;
    }

    case 10: {
      enterOuterAlt(_localctx, 10);
      setState(97);
      switchStatement();
      break;
    }

    case 11: {
      enterOuterAlt(_localctx, 11);
      setState(98);
      readStatement();
      break;
    }

    case 12: {
      enterOuterAlt(_localctx, 12);
      setState(99);
      writeStatement();
      break;
    }

    case 13: {
      enterOuterAlt(_localctx, 13);
      setState(100);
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
    setState(103);
    type();
    setState(104);
    match(JazykParser::PROMENNA);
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
    setState(109);
    type();
    setState(110);
    match(JazykParser::KONSTANTA);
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
    setState(115);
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
    setState(117);
    match(JazykParser::IDENTIFIER);
    setState(118);
    match(JazykParser::JE);
    setState(119);
    expression();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- MultipleAssignmentContext ------------------------------------------------------------------

JazykParser::MultipleAssignmentContext::MultipleAssignmentContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<tree::TerminalNode *> JazykParser::MultipleAssignmentContext::IDENTIFIER() {
  return getTokens(JazykParser::IDENTIFIER);
}

tree::TerminalNode* JazykParser::MultipleAssignmentContext::IDENTIFIER(size_t i) {
  return getToken(JazykParser::IDENTIFIER, i);
}

tree::TerminalNode* JazykParser::MultipleAssignmentContext::JE() {
  return getToken(JazykParser::JE, 0);
}

std::vector<JazykParser::ExpressionContext *> JazykParser::MultipleAssignmentContext::expression() {
  return getRuleContexts<JazykParser::ExpressionContext>();
}

JazykParser::ExpressionContext* JazykParser::MultipleAssignmentContext::expression(size_t i) {
  return getRuleContext<JazykParser::ExpressionContext>(i);
}

std::vector<tree::TerminalNode *> JazykParser::MultipleAssignmentContext::COMMA() {
  return getTokens(JazykParser::COMMA);
}

tree::TerminalNode* JazykParser::MultipleAssignmentContext::COMMA(size_t i) {
  return getToken(JazykParser::COMMA, i);
}


size_t JazykParser::MultipleAssignmentContext::getRuleIndex() const {
  return JazykParser::RuleMultipleAssignment;
}


std::any JazykParser::MultipleAssignmentContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<JazykVisitor*>(visitor))
    return parserVisitor->visitMultipleAssignment(this);
  else
    return visitor->visitChildren(this);
}

JazykParser::MultipleAssignmentContext* JazykParser::multipleAssignment() {
  MultipleAssignmentContext *_localctx = _tracker.createInstance<MultipleAssignmentContext>(_ctx, getState());
  enterRule(_localctx, 12, JazykParser::RuleMultipleAssignment);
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
    setState(121);
    match(JazykParser::IDENTIFIER);
    setState(124); 
    _errHandler->sync(this);
    _la = _input->LA(1);
    do {
      setState(122);
      match(JazykParser::COMMA);
      setState(123);
      match(JazykParser::IDENTIFIER);
      setState(126); 
      _errHandler->sync(this);
      _la = _input->LA(1);
    } while (_la == JazykParser::COMMA);
    setState(128);
    match(JazykParser::JE);
    setState(129);
    expression();
    setState(132); 
    _errHandler->sync(this);
    _la = _input->LA(1);
    do {
      setState(130);
      match(JazykParser::COMMA);
      setState(131);
      expression();
      setState(134); 
      _errHandler->sync(this);
      _la = _input->LA(1);
    } while (_la == JazykParser::COMMA);
   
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
  enterRule(_localctx, 14, JazykParser::RuleIfStatement);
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
    setState(136);
    match(JazykParser::POKUD);
    setState(137);
    expression();
    setState(138);
    match(JazykParser::PAK);
    setState(142);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == JazykParser::SEMICOLON

    || _la == JazykParser::NEWLINE) {
      setState(139);
      separators();
      setState(144);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(145);
    statementList();
    setState(154);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == JazykParser::JINAK) {
      setState(146);
      match(JazykParser::JINAK);
      setState(150);
      _errHandler->sync(this);
      _la = _input->LA(1);
      while (_la == JazykParser::SEMICOLON

      || _la == JazykParser::NEWLINE) {
        setState(147);
        separators();
        setState(152);
        _errHandler->sync(this);
        _la = _input->LA(1);
      }
      setState(153);
      statementList();
    }
    setState(156);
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
  enterRule(_localctx, 16, JazykParser::RuleWhileStatement);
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
    setState(158);
    match(JazykParser::DOKUD);
    setState(159);
    expression();
    setState(160);
    match(JazykParser::DELEJ);
    setState(164);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == JazykParser::SEMICOLON

    || _la == JazykParser::NEWLINE) {
      setState(161);
      separators();
      setState(166);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(167);
    statementList();
    setState(168);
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
  enterRule(_localctx, 18, JazykParser::RuleForStatement);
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
    match(JazykParser::PRO);
    setState(171);
    match(JazykParser::IDENTIFIER);
    setState(172);
    match(JazykParser::OD);
    setState(173);
    expression();
    setState(174);
    match(JazykParser::DO);
    setState(175);
    expression();
    setState(176);
    match(JazykParser::DELEJ);
    setState(180);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == JazykParser::SEMICOLON

    || _la == JazykParser::NEWLINE) {
      setState(177);
      separators();
      setState(182);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(183);
    statementList();
    setState(184);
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
  enterRule(_localctx, 20, JazykParser::RuleRepeatUntilStatement);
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
    setState(186);
    match(JazykParser::OPAKUJ);
    setState(190);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == JazykParser::SEMICOLON

    || _la == JazykParser::NEWLINE) {
      setState(187);
      separators();
      setState(192);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(193);
    statementList();
    setState(194);
    match(JazykParser::DOKUD);
    setState(195);
    expression();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- DoWhileStatementContext ------------------------------------------------------------------

JazykParser::DoWhileStatementContext::DoWhileStatementContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* JazykParser::DoWhileStatementContext::DELEJ() {
  return getToken(JazykParser::DELEJ, 0);
}

JazykParser::StatementListContext* JazykParser::DoWhileStatementContext::statementList() {
  return getRuleContext<JazykParser::StatementListContext>(0);
}

tree::TerminalNode* JazykParser::DoWhileStatementContext::DOKUD() {
  return getToken(JazykParser::DOKUD, 0);
}

JazykParser::ExpressionContext* JazykParser::DoWhileStatementContext::expression() {
  return getRuleContext<JazykParser::ExpressionContext>(0);
}

std::vector<JazykParser::SeparatorsContext *> JazykParser::DoWhileStatementContext::separators() {
  return getRuleContexts<JazykParser::SeparatorsContext>();
}

JazykParser::SeparatorsContext* JazykParser::DoWhileStatementContext::separators(size_t i) {
  return getRuleContext<JazykParser::SeparatorsContext>(i);
}


size_t JazykParser::DoWhileStatementContext::getRuleIndex() const {
  return JazykParser::RuleDoWhileStatement;
}


std::any JazykParser::DoWhileStatementContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<JazykVisitor*>(visitor))
    return parserVisitor->visitDoWhileStatement(this);
  else
    return visitor->visitChildren(this);
}

JazykParser::DoWhileStatementContext* JazykParser::doWhileStatement() {
  DoWhileStatementContext *_localctx = _tracker.createInstance<DoWhileStatementContext>(_ctx, getState());
  enterRule(_localctx, 22, JazykParser::RuleDoWhileStatement);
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
    setState(197);
    match(JazykParser::DELEJ);
    setState(201);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == JazykParser::SEMICOLON

    || _la == JazykParser::NEWLINE) {
      setState(198);
      separators();
      setState(203);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(204);
    statementList();
    setState(205);
    match(JazykParser::DOKUD);
    setState(206);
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
  enterRule(_localctx, 24, JazykParser::RuleSwitchStatement);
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
    setState(208);
    match(JazykParser::VYBER);
    setState(209);
    expression();
    setState(213);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == JazykParser::SEMICOLON

    || _la == JazykParser::NEWLINE) {
      setState(210);
      separators();
      setState(215);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(217); 
    _errHandler->sync(this);
    _la = _input->LA(1);
    do {
      setState(216);
      caseClause();
      setState(219); 
      _errHandler->sync(this);
      _la = _input->LA(1);
    } while (_la == JazykParser::PRIPAD);
    setState(230);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == JazykParser::JINAK) {
      setState(221);
      match(JazykParser::JINAK);
      setState(222);
      match(JazykParser::DVOJBODKA);
      setState(226);
      _errHandler->sync(this);
      _la = _input->LA(1);
      while (_la == JazykParser::SEMICOLON

      || _la == JazykParser::NEWLINE) {
        setState(223);
        separators();
        setState(228);
        _errHandler->sync(this);
        _la = _input->LA(1);
      }
      setState(229);
      statementList();
    }
    setState(232);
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
  enterRule(_localctx, 26, JazykParser::RuleCaseClause);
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
    setState(234);
    match(JazykParser::PRIPAD);
    setState(235);
    match(JazykParser::INTEGER);
    setState(236);
    match(JazykParser::DVOJBODKA);
    setState(240);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == JazykParser::SEMICOLON

    || _la == JazykParser::NEWLINE) {
      setState(237);
      separators();
      setState(242);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(243);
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
  enterRule(_localctx, 28, JazykParser::RuleStatementList);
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
    setState(254);
    _errHandler->sync(this);
    alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 21, _ctx);
    while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER) {
      if (alt == 1) {
        setState(245);
        statement();
        setState(249);
        _errHandler->sync(this);
        _la = _input->LA(1);
        while (_la == JazykParser::SEMICOLON

        || _la == JazykParser::NEWLINE) {
          setState(246);
          separators();
          setState(251);
          _errHandler->sync(this);
          _la = _input->LA(1);
        } 
      }
      setState(256);
      _errHandler->sync(this);
      alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 21, _ctx);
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
  enterRule(_localctx, 30, JazykParser::RuleReadStatement);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(257);
    match(JazykParser::PRECTI);
    setState(258);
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
  enterRule(_localctx, 32, JazykParser::RuleWriteStatement);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(260);
    match(JazykParser::VYPIS);
    setState(261);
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
  enterRule(_localctx, 34, JazykParser::RuleProcedureDeclaration);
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
    match(JazykParser::PROCEDURA);
    setState(264);
    match(JazykParser::IDENTIFIER);
    setState(268);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == JazykParser::SEMICOLON

    || _la == JazykParser::NEWLINE) {
      setState(265);
      separators();
      setState(270);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(271);
    statementList();
    setState(272);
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
  enterRule(_localctx, 36, JazykParser::RuleProcedureCall);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(274);
    match(JazykParser::ZAVOLEJ);
    setState(275);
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

tree::TerminalNode* JazykParser::ExpressionContext::QUESTION() {
  return getToken(JazykParser::QUESTION, 0);
}

std::vector<JazykParser::ExpressionContext *> JazykParser::ExpressionContext::expression() {
  return getRuleContexts<JazykParser::ExpressionContext>();
}

JazykParser::ExpressionContext* JazykParser::ExpressionContext::expression(size_t i) {
  return getRuleContext<JazykParser::ExpressionContext>(i);
}

tree::TerminalNode* JazykParser::ExpressionContext::DVOJBODKA() {
  return getToken(JazykParser::DVOJBODKA, 0);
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
  enterRule(_localctx, 38, JazykParser::RuleExpression);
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
    setState(277);
    logicalOr();
    setState(283);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == JazykParser::QUESTION) {
      setState(278);
      match(JazykParser::QUESTION);
      setState(279);
      expression();
      setState(280);
      match(JazykParser::DVOJBODKA);
      setState(281);
      expression();
    }
   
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
  enterRule(_localctx, 40, JazykParser::RuleLogicalOr);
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
    setState(285);
    logicalAnd();
    setState(290);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == JazykParser::NEBO) {
      setState(286);
      match(JazykParser::NEBO);
      setState(287);
      logicalAnd();
      setState(292);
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
  enterRule(_localctx, 42, JazykParser::RuleLogicalAnd);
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
    setState(293);
    comparison();
    setState(298);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == JazykParser::A) {
      setState(294);
      match(JazykParser::A);
      setState(295);
      comparison();
      setState(300);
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
  enterRule(_localctx, 44, JazykParser::RuleComparison);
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
    setState(301);
    additive();
    setState(304);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & 1056964608) != 0)) {
      setState(302);
      _la = _input->LA(1);
      if (!((((_la & ~ 0x3fULL) == 0) &&
        ((1ULL << _la) & 1056964608) != 0))) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      setState(303);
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
  enterRule(_localctx, 46, JazykParser::RuleAdditive);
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
    setState(306);
    multiplicative();
    setState(311);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == JazykParser::PLUS

    || _la == JazykParser::MINUS) {
      setState(307);
      _la = _input->LA(1);
      if (!(_la == JazykParser::PLUS

      || _la == JazykParser::MINUS)) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      setState(308);
      multiplicative();
      setState(313);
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
  enterRule(_localctx, 48, JazykParser::RuleMultiplicative);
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
    setState(314);
    unary();
    setState(319);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == JazykParser::KRAT

    || _la == JazykParser::DELENO) {
      setState(315);
      _la = _input->LA(1);
      if (!(_la == JazykParser::KRAT

      || _la == JazykParser::DELENO)) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      setState(316);
      unary();
      setState(321);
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
  enterRule(_localctx, 50, JazykParser::RuleUnary);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(327);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case JazykParser::NE: {
        enterOuterAlt(_localctx, 1);
        setState(322);
        match(JazykParser::NE);
        setState(323);
        unary();
        break;
      }

      case JazykParser::MINUS: {
        enterOuterAlt(_localctx, 2);
        setState(324);
        match(JazykParser::MINUS);
        setState(325);
        unary();
        break;
      }

      case JazykParser::PRAVDA:
      case JazykParser::NEPRAVDA:
      case JazykParser::LPAREN:
      case JazykParser::INTEGER:
      case JazykParser::IDENTIFIER: {
        enterOuterAlt(_localctx, 3);
        setState(326);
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
  enterRule(_localctx, 52, JazykParser::RulePrimary);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(337);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case JazykParser::INTEGER: {
        enterOuterAlt(_localctx, 1);
        setState(329);
        match(JazykParser::INTEGER);
        break;
      }

      case JazykParser::PRAVDA: {
        enterOuterAlt(_localctx, 2);
        setState(330);
        match(JazykParser::PRAVDA);
        break;
      }

      case JazykParser::NEPRAVDA: {
        enterOuterAlt(_localctx, 3);
        setState(331);
        match(JazykParser::NEPRAVDA);
        break;
      }

      case JazykParser::IDENTIFIER: {
        enterOuterAlt(_localctx, 4);
        setState(332);
        match(JazykParser::IDENTIFIER);
        break;
      }

      case JazykParser::LPAREN: {
        enterOuterAlt(_localctx, 5);
        setState(333);
        match(JazykParser::LPAREN);
        setState(334);
        expression();
        setState(335);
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
  enterRule(_localctx, 54, JazykParser::RuleSeparators);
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
    setState(340); 
    _errHandler->sync(this);
    alt = 1;
    do {
      switch (alt) {
        case 1: {
              setState(339);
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
      setState(342); 
      _errHandler->sync(this);
      alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 31, _ctx);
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
