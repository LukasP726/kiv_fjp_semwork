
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
      "type", "assignment", "chainedAssignment", "multipleAssignment", "ifStatement", 
      "whileStatement", "forStatement", "repeatUntilStatement", "doWhileStatement", 
      "switchStatement", "caseClause", "statementList", "readStatement", 
      "writeStatement", "procedureDeclaration", "returnStatement", "parameterList", 
      "parameterDeclaration", "procedureCall", "functionCall", "argumentList", 
      "expression", "logicalOr", "logicalAnd", "comparison", "additive", 
      "multiplicative", "unary", "primary", "separators"
    },
    std::vector<std::string>{
      "", "'procedura'", "'zavolej'", "'celo\\u010D\\u00EDseln\\u00E1'", 
      "'logick\\u00E1'", "'prom\\u011Bnn\\u00E1'", "'konstanta'", "'pokud'", 
      "'pak'", "'jinak'", "'dokud'", "'pro'", "'od'", "'do'", "'d\\u011Blej'", 
      "'konec'", "'opakuj'", "'vyber'", "'pripad'", "':'", "'p\\u0159e\\u010Dti'", 
      "'vypi\\u0161'", "'pravda'", "'nepravda'", "'vrac\\u00ED'", "'vra\\u0165'", 
      "'je v\\u011Bt\\u0161\\u00ED nebo rovno'", "'je men\\u0161\\u00ED nebo rovno'", 
      "'je v\\u011Bt\\u0161\\u00ED ne\\u017E'", "'je men\\u0161\\u00ED ne\\u017E'", 
      "'je rovno'", "'nen\\u00ED rovno'", "'plus'", "", "'kr\\u00E1t'", 
      "'d\\u011Bleno'", "'nebo'", "'ne'", "'a'", "'je'", "'('", "')'", "';'", 
      "'\\u003F'", "','"
    },
    std::vector<std::string>{
      "", "PROCEDURA", "ZAVOLEJ", "CELOCISSELNA", "LOGICKA", "PROMENNA", 
      "KONSTANTA", "POKUD", "PAK", "JINAK", "DOKUD", "PRO", "OD", "DO", 
      "DELEJ", "KONEC", "OPAKUJ", "VYBER", "PRIPAD", "DVOJBODKA", "PRECTI", 
      "VYPIS", "PRAVDA", "NEPRAVDA", "VRACI", "VRAT", "JE_VETSI_NEBO_ROVNO", 
      "JE_MENSI_NEBO_ROVNO", "JE_VETSI_NEZ", "JE_MENSI_NEZ", "JE_ROVNO", 
      "NENI_ROVNO", "PLUS", "MINUS", "KRAT", "DELENO", "NEBO", "NE", "A", 
      "JE", "LPAREN", "RPAREN", "SEMICOLON", "QUESTION", "COMMA", "INTEGER", 
      "IDENTIFIER", "COMMENT", "NEWLINE", "WS"
    }
  );
  static const int32_t serializedATNSegment[] = {
  	4,1,49,416,2,0,7,0,2,1,7,1,2,2,7,2,2,3,7,3,2,4,7,4,2,5,7,5,2,6,7,6,2,
  	7,7,7,2,8,7,8,2,9,7,9,2,10,7,10,2,11,7,11,2,12,7,12,2,13,7,13,2,14,7,
  	14,2,15,7,15,2,16,7,16,2,17,7,17,2,18,7,18,2,19,7,19,2,20,7,20,2,21,7,
  	21,2,22,7,22,2,23,7,23,2,24,7,24,2,25,7,25,2,26,7,26,2,27,7,27,2,28,7,
  	28,2,29,7,29,2,30,7,30,2,31,7,31,2,32,7,32,2,33,7,33,1,0,5,0,70,8,0,10,
  	0,12,0,73,9,0,1,0,1,0,5,0,77,8,0,10,0,12,0,80,9,0,5,0,82,8,0,10,0,12,
  	0,85,9,0,1,0,1,0,5,0,89,8,0,10,0,12,0,92,9,0,5,0,94,8,0,10,0,12,0,97,
  	9,0,1,0,1,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
  	1,3,1,116,8,1,1,2,1,2,1,2,1,2,1,2,1,2,1,3,1,3,1,3,1,3,1,3,1,3,1,4,1,4,
  	1,5,1,5,1,5,1,5,1,6,1,6,1,6,4,6,139,8,6,11,6,12,6,140,1,6,1,6,1,6,1,7,
  	1,7,1,7,4,7,149,8,7,11,7,12,7,150,1,7,1,7,1,7,1,7,4,7,157,8,7,11,7,12,
  	7,158,1,8,1,8,1,8,1,8,5,8,165,8,8,10,8,12,8,168,9,8,1,8,1,8,1,8,5,8,173,
  	8,8,10,8,12,8,176,9,8,1,8,3,8,179,8,8,1,8,1,8,1,9,1,9,1,9,1,9,5,9,187,
  	8,9,10,9,12,9,190,9,9,1,9,1,9,1,9,1,10,1,10,1,10,1,10,1,10,1,10,1,10,
  	1,10,5,10,203,8,10,10,10,12,10,206,9,10,1,10,1,10,1,10,1,11,1,11,5,11,
  	213,8,11,10,11,12,11,216,9,11,1,11,1,11,1,11,1,11,1,12,1,12,5,12,224,
  	8,12,10,12,12,12,227,9,12,1,12,1,12,1,12,1,12,1,13,1,13,1,13,5,13,236,
  	8,13,10,13,12,13,239,9,13,1,13,4,13,242,8,13,11,13,12,13,243,1,13,1,13,
  	1,13,5,13,249,8,13,10,13,12,13,252,9,13,1,13,3,13,255,8,13,1,13,1,13,
  	1,14,1,14,1,14,1,14,5,14,263,8,14,10,14,12,14,266,9,14,1,14,1,14,1,15,
  	1,15,5,15,272,8,15,10,15,12,15,275,9,15,5,15,277,8,15,10,15,12,15,280,
  	9,15,1,16,1,16,1,16,1,17,1,17,1,17,1,18,1,18,1,18,1,18,3,18,292,8,18,
  	1,18,3,18,295,8,18,1,18,1,18,3,18,299,8,18,1,18,5,18,302,8,18,10,18,12,
  	18,305,9,18,1,18,1,18,1,18,1,19,1,19,1,19,1,20,1,20,1,20,5,20,316,8,20,
  	10,20,12,20,319,9,20,1,21,1,21,1,21,1,22,1,22,1,22,1,22,3,22,328,8,22,
  	1,22,3,22,331,8,22,1,23,1,23,1,23,3,23,336,8,23,1,23,1,23,1,24,1,24,1,
  	24,5,24,343,8,24,10,24,12,24,346,9,24,1,25,1,25,1,25,1,25,1,25,1,25,3,
  	25,354,8,25,1,26,1,26,1,26,5,26,359,8,26,10,26,12,26,362,9,26,1,27,1,
  	27,1,27,5,27,367,8,27,10,27,12,27,370,9,27,1,28,1,28,1,28,3,28,375,8,
  	28,1,29,1,29,1,29,5,29,380,8,29,10,29,12,29,383,9,29,1,30,1,30,1,30,5,
  	30,388,8,30,10,30,12,30,391,9,30,1,31,1,31,1,31,1,31,1,31,3,31,398,8,
  	31,1,32,1,32,1,32,1,32,1,32,1,32,1,32,1,32,1,32,3,32,409,8,32,1,33,4,
  	33,412,8,33,11,33,12,33,413,1,33,0,0,34,0,2,4,6,8,10,12,14,16,18,20,22,
  	24,26,28,30,32,34,36,38,40,42,44,46,48,50,52,54,56,58,60,62,64,66,0,5,
  	1,0,3,4,1,0,26,31,1,0,32,33,1,0,34,35,2,0,42,42,48,48,440,0,71,1,0,0,
  	0,2,115,1,0,0,0,4,117,1,0,0,0,6,123,1,0,0,0,8,129,1,0,0,0,10,131,1,0,
  	0,0,12,135,1,0,0,0,14,145,1,0,0,0,16,160,1,0,0,0,18,182,1,0,0,0,20,194,
  	1,0,0,0,22,210,1,0,0,0,24,221,1,0,0,0,26,232,1,0,0,0,28,258,1,0,0,0,30,
  	278,1,0,0,0,32,281,1,0,0,0,34,284,1,0,0,0,36,287,1,0,0,0,38,309,1,0,0,
  	0,40,312,1,0,0,0,42,320,1,0,0,0,44,323,1,0,0,0,46,332,1,0,0,0,48,339,
  	1,0,0,0,50,347,1,0,0,0,52,355,1,0,0,0,54,363,1,0,0,0,56,371,1,0,0,0,58,
  	376,1,0,0,0,60,384,1,0,0,0,62,397,1,0,0,0,64,408,1,0,0,0,66,411,1,0,0,
  	0,68,70,3,66,33,0,69,68,1,0,0,0,70,73,1,0,0,0,71,69,1,0,0,0,71,72,1,0,
  	0,0,72,83,1,0,0,0,73,71,1,0,0,0,74,78,3,36,18,0,75,77,3,66,33,0,76,75,
  	1,0,0,0,77,80,1,0,0,0,78,76,1,0,0,0,78,79,1,0,0,0,79,82,1,0,0,0,80,78,
  	1,0,0,0,81,74,1,0,0,0,82,85,1,0,0,0,83,81,1,0,0,0,83,84,1,0,0,0,84,95,
  	1,0,0,0,85,83,1,0,0,0,86,90,3,2,1,0,87,89,3,66,33,0,88,87,1,0,0,0,89,
  	92,1,0,0,0,90,88,1,0,0,0,90,91,1,0,0,0,91,94,1,0,0,0,92,90,1,0,0,0,93,
  	86,1,0,0,0,94,97,1,0,0,0,95,93,1,0,0,0,95,96,1,0,0,0,96,98,1,0,0,0,97,
  	95,1,0,0,0,98,99,5,0,0,1,99,1,1,0,0,0,100,116,3,4,2,0,101,116,3,6,3,0,
  	102,116,3,12,6,0,103,116,3,10,5,0,104,116,3,14,7,0,105,116,3,16,8,0,106,
  	116,3,18,9,0,107,116,3,20,10,0,108,116,3,22,11,0,109,116,3,24,12,0,110,
  	116,3,26,13,0,111,116,3,32,16,0,112,116,3,34,17,0,113,116,3,44,22,0,114,
  	116,3,38,19,0,115,100,1,0,0,0,115,101,1,0,0,0,115,102,1,0,0,0,115,103,
  	1,0,0,0,115,104,1,0,0,0,115,105,1,0,0,0,115,106,1,0,0,0,115,107,1,0,0,
  	0,115,108,1,0,0,0,115,109,1,0,0,0,115,110,1,0,0,0,115,111,1,0,0,0,115,
  	112,1,0,0,0,115,113,1,0,0,0,115,114,1,0,0,0,116,3,1,0,0,0,117,118,3,8,
  	4,0,118,119,5,5,0,0,119,120,5,46,0,0,120,121,5,39,0,0,121,122,3,50,25,
  	0,122,5,1,0,0,0,123,124,3,8,4,0,124,125,5,6,0,0,125,126,5,46,0,0,126,
  	127,5,39,0,0,127,128,3,50,25,0,128,7,1,0,0,0,129,130,7,0,0,0,130,9,1,
  	0,0,0,131,132,5,46,0,0,132,133,5,39,0,0,133,134,3,50,25,0,134,11,1,0,
  	0,0,135,138,5,46,0,0,136,137,5,39,0,0,137,139,5,46,0,0,138,136,1,0,0,
  	0,139,140,1,0,0,0,140,138,1,0,0,0,140,141,1,0,0,0,141,142,1,0,0,0,142,
  	143,5,39,0,0,143,144,3,50,25,0,144,13,1,0,0,0,145,148,5,46,0,0,146,147,
  	5,44,0,0,147,149,5,46,0,0,148,146,1,0,0,0,149,150,1,0,0,0,150,148,1,0,
  	0,0,150,151,1,0,0,0,151,152,1,0,0,0,152,153,5,39,0,0,153,156,3,50,25,
  	0,154,155,5,44,0,0,155,157,3,50,25,0,156,154,1,0,0,0,157,158,1,0,0,0,
  	158,156,1,0,0,0,158,159,1,0,0,0,159,15,1,0,0,0,160,161,5,7,0,0,161,162,
  	3,50,25,0,162,166,5,8,0,0,163,165,3,66,33,0,164,163,1,0,0,0,165,168,1,
  	0,0,0,166,164,1,0,0,0,166,167,1,0,0,0,167,169,1,0,0,0,168,166,1,0,0,0,
  	169,178,3,30,15,0,170,174,5,9,0,0,171,173,3,66,33,0,172,171,1,0,0,0,173,
  	176,1,0,0,0,174,172,1,0,0,0,174,175,1,0,0,0,175,177,1,0,0,0,176,174,1,
  	0,0,0,177,179,3,30,15,0,178,170,1,0,0,0,178,179,1,0,0,0,179,180,1,0,0,
  	0,180,181,5,15,0,0,181,17,1,0,0,0,182,183,5,10,0,0,183,184,3,50,25,0,
  	184,188,5,14,0,0,185,187,3,66,33,0,186,185,1,0,0,0,187,190,1,0,0,0,188,
  	186,1,0,0,0,188,189,1,0,0,0,189,191,1,0,0,0,190,188,1,0,0,0,191,192,3,
  	30,15,0,192,193,5,15,0,0,193,19,1,0,0,0,194,195,5,11,0,0,195,196,5,46,
  	0,0,196,197,5,12,0,0,197,198,3,50,25,0,198,199,5,13,0,0,199,200,3,50,
  	25,0,200,204,5,14,0,0,201,203,3,66,33,0,202,201,1,0,0,0,203,206,1,0,0,
  	0,204,202,1,0,0,0,204,205,1,0,0,0,205,207,1,0,0,0,206,204,1,0,0,0,207,
  	208,3,30,15,0,208,209,5,15,0,0,209,21,1,0,0,0,210,214,5,16,0,0,211,213,
  	3,66,33,0,212,211,1,0,0,0,213,216,1,0,0,0,214,212,1,0,0,0,214,215,1,0,
  	0,0,215,217,1,0,0,0,216,214,1,0,0,0,217,218,3,30,15,0,218,219,5,10,0,
  	0,219,220,3,50,25,0,220,23,1,0,0,0,221,225,5,14,0,0,222,224,3,66,33,0,
  	223,222,1,0,0,0,224,227,1,0,0,0,225,223,1,0,0,0,225,226,1,0,0,0,226,228,
  	1,0,0,0,227,225,1,0,0,0,228,229,3,30,15,0,229,230,5,10,0,0,230,231,3,
  	50,25,0,231,25,1,0,0,0,232,233,5,17,0,0,233,237,3,50,25,0,234,236,3,66,
  	33,0,235,234,1,0,0,0,236,239,1,0,0,0,237,235,1,0,0,0,237,238,1,0,0,0,
  	238,241,1,0,0,0,239,237,1,0,0,0,240,242,3,28,14,0,241,240,1,0,0,0,242,
  	243,1,0,0,0,243,241,1,0,0,0,243,244,1,0,0,0,244,254,1,0,0,0,245,246,5,
  	9,0,0,246,250,5,19,0,0,247,249,3,66,33,0,248,247,1,0,0,0,249,252,1,0,
  	0,0,250,248,1,0,0,0,250,251,1,0,0,0,251,253,1,0,0,0,252,250,1,0,0,0,253,
  	255,3,30,15,0,254,245,1,0,0,0,254,255,1,0,0,0,255,256,1,0,0,0,256,257,
  	5,15,0,0,257,27,1,0,0,0,258,259,5,18,0,0,259,260,5,45,0,0,260,264,5,19,
  	0,0,261,263,3,66,33,0,262,261,1,0,0,0,263,266,1,0,0,0,264,262,1,0,0,0,
  	264,265,1,0,0,0,265,267,1,0,0,0,266,264,1,0,0,0,267,268,3,30,15,0,268,
  	29,1,0,0,0,269,273,3,2,1,0,270,272,3,66,33,0,271,270,1,0,0,0,272,275,
  	1,0,0,0,273,271,1,0,0,0,273,274,1,0,0,0,274,277,1,0,0,0,275,273,1,0,0,
  	0,276,269,1,0,0,0,277,280,1,0,0,0,278,276,1,0,0,0,278,279,1,0,0,0,279,
  	31,1,0,0,0,280,278,1,0,0,0,281,282,5,20,0,0,282,283,5,46,0,0,283,33,1,
  	0,0,0,284,285,5,21,0,0,285,286,3,50,25,0,286,35,1,0,0,0,287,288,5,1,0,
  	0,288,294,5,46,0,0,289,291,5,40,0,0,290,292,3,40,20,0,291,290,1,0,0,0,
  	291,292,1,0,0,0,292,293,1,0,0,0,293,295,5,41,0,0,294,289,1,0,0,0,294,
  	295,1,0,0,0,295,298,1,0,0,0,296,297,5,24,0,0,297,299,3,8,4,0,298,296,
  	1,0,0,0,298,299,1,0,0,0,299,303,1,0,0,0,300,302,3,66,33,0,301,300,1,0,
  	0,0,302,305,1,0,0,0,303,301,1,0,0,0,303,304,1,0,0,0,304,306,1,0,0,0,305,
  	303,1,0,0,0,306,307,3,30,15,0,307,308,5,15,0,0,308,37,1,0,0,0,309,310,
  	5,25,0,0,310,311,3,50,25,0,311,39,1,0,0,0,312,317,3,42,21,0,313,314,5,
  	44,0,0,314,316,3,42,21,0,315,313,1,0,0,0,316,319,1,0,0,0,317,315,1,0,
  	0,0,317,318,1,0,0,0,318,41,1,0,0,0,319,317,1,0,0,0,320,321,3,8,4,0,321,
  	322,5,46,0,0,322,43,1,0,0,0,323,324,5,2,0,0,324,330,5,46,0,0,325,327,
  	5,40,0,0,326,328,3,48,24,0,327,326,1,0,0,0,327,328,1,0,0,0,328,329,1,
  	0,0,0,329,331,5,41,0,0,330,325,1,0,0,0,330,331,1,0,0,0,331,45,1,0,0,0,
  	332,333,5,46,0,0,333,335,5,40,0,0,334,336,3,48,24,0,335,334,1,0,0,0,335,
  	336,1,0,0,0,336,337,1,0,0,0,337,338,5,41,0,0,338,47,1,0,0,0,339,344,3,
  	50,25,0,340,341,5,44,0,0,341,343,3,50,25,0,342,340,1,0,0,0,343,346,1,
  	0,0,0,344,342,1,0,0,0,344,345,1,0,0,0,345,49,1,0,0,0,346,344,1,0,0,0,
  	347,353,3,52,26,0,348,349,5,43,0,0,349,350,3,50,25,0,350,351,5,19,0,0,
  	351,352,3,50,25,0,352,354,1,0,0,0,353,348,1,0,0,0,353,354,1,0,0,0,354,
  	51,1,0,0,0,355,360,3,54,27,0,356,357,5,36,0,0,357,359,3,54,27,0,358,356,
  	1,0,0,0,359,362,1,0,0,0,360,358,1,0,0,0,360,361,1,0,0,0,361,53,1,0,0,
  	0,362,360,1,0,0,0,363,368,3,56,28,0,364,365,5,38,0,0,365,367,3,56,28,
  	0,366,364,1,0,0,0,367,370,1,0,0,0,368,366,1,0,0,0,368,369,1,0,0,0,369,
  	55,1,0,0,0,370,368,1,0,0,0,371,374,3,58,29,0,372,373,7,1,0,0,373,375,
  	3,58,29,0,374,372,1,0,0,0,374,375,1,0,0,0,375,57,1,0,0,0,376,381,3,60,
  	30,0,377,378,7,2,0,0,378,380,3,60,30,0,379,377,1,0,0,0,380,383,1,0,0,
  	0,381,379,1,0,0,0,381,382,1,0,0,0,382,59,1,0,0,0,383,381,1,0,0,0,384,
  	389,3,62,31,0,385,386,7,3,0,0,386,388,3,62,31,0,387,385,1,0,0,0,388,391,
  	1,0,0,0,389,387,1,0,0,0,389,390,1,0,0,0,390,61,1,0,0,0,391,389,1,0,0,
  	0,392,393,5,37,0,0,393,398,3,62,31,0,394,395,5,33,0,0,395,398,3,62,31,
  	0,396,398,3,64,32,0,397,392,1,0,0,0,397,394,1,0,0,0,397,396,1,0,0,0,398,
  	63,1,0,0,0,399,409,5,45,0,0,400,409,5,22,0,0,401,409,5,23,0,0,402,409,
  	3,46,23,0,403,409,5,46,0,0,404,405,5,40,0,0,405,406,3,50,25,0,406,407,
  	5,41,0,0,407,409,1,0,0,0,408,399,1,0,0,0,408,400,1,0,0,0,408,401,1,0,
  	0,0,408,402,1,0,0,0,408,403,1,0,0,0,408,404,1,0,0,0,409,65,1,0,0,0,410,
  	412,7,4,0,0,411,410,1,0,0,0,412,413,1,0,0,0,413,411,1,0,0,0,413,414,1,
  	0,0,0,414,67,1,0,0,0,41,71,78,83,90,95,115,140,150,158,166,174,178,188,
  	204,214,225,237,243,250,254,264,273,278,291,294,298,303,317,327,330,335,
  	344,353,360,368,374,381,389,397,408,413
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
    setState(71);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == JazykParser::SEMICOLON

    || _la == JazykParser::NEWLINE) {
      setState(68);
      separators();
      setState(73);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(83);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == JazykParser::PROCEDURA) {
      setState(74);
      procedureDeclaration();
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
    setState(95);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & 70368781094044) != 0)) {
      setState(86);
      statement();
      setState(90);
      _errHandler->sync(this);
      _la = _input->LA(1);
      while (_la == JazykParser::SEMICOLON

      || _la == JazykParser::NEWLINE) {
        setState(87);
        separators();
        setState(92);
        _errHandler->sync(this);
        _la = _input->LA(1);
      }
      setState(97);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(98);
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

JazykParser::ChainedAssignmentContext* JazykParser::StatementContext::chainedAssignment() {
  return getRuleContext<JazykParser::ChainedAssignmentContext>(0);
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

JazykParser::ReturnStatementContext* JazykParser::StatementContext::returnStatement() {
  return getRuleContext<JazykParser::ReturnStatementContext>(0);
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
    setState(115);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 5, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(100);
      variableDeclaration();
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(101);
      constantDeclaration();
      break;
    }

    case 3: {
      enterOuterAlt(_localctx, 3);
      setState(102);
      chainedAssignment();
      break;
    }

    case 4: {
      enterOuterAlt(_localctx, 4);
      setState(103);
      assignment();
      break;
    }

    case 5: {
      enterOuterAlt(_localctx, 5);
      setState(104);
      multipleAssignment();
      break;
    }

    case 6: {
      enterOuterAlt(_localctx, 6);
      setState(105);
      ifStatement();
      break;
    }

    case 7: {
      enterOuterAlt(_localctx, 7);
      setState(106);
      whileStatement();
      break;
    }

    case 8: {
      enterOuterAlt(_localctx, 8);
      setState(107);
      forStatement();
      break;
    }

    case 9: {
      enterOuterAlt(_localctx, 9);
      setState(108);
      repeatUntilStatement();
      break;
    }

    case 10: {
      enterOuterAlt(_localctx, 10);
      setState(109);
      doWhileStatement();
      break;
    }

    case 11: {
      enterOuterAlt(_localctx, 11);
      setState(110);
      switchStatement();
      break;
    }

    case 12: {
      enterOuterAlt(_localctx, 12);
      setState(111);
      readStatement();
      break;
    }

    case 13: {
      enterOuterAlt(_localctx, 13);
      setState(112);
      writeStatement();
      break;
    }

    case 14: {
      enterOuterAlt(_localctx, 14);
      setState(113);
      procedureCall();
      break;
    }

    case 15: {
      enterOuterAlt(_localctx, 15);
      setState(114);
      returnStatement();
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
    setState(117);
    type();
    setState(118);
    match(JazykParser::PROMENNA);
    setState(119);
    match(JazykParser::IDENTIFIER);
    setState(120);
    match(JazykParser::JE);
    setState(121);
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
    setState(123);
    type();
    setState(124);
    match(JazykParser::KONSTANTA);
    setState(125);
    match(JazykParser::IDENTIFIER);
    setState(126);
    match(JazykParser::JE);
    setState(127);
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
    setState(129);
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
    setState(131);
    match(JazykParser::IDENTIFIER);
    setState(132);
    match(JazykParser::JE);
    setState(133);
    expression();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ChainedAssignmentContext ------------------------------------------------------------------

JazykParser::ChainedAssignmentContext::ChainedAssignmentContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<tree::TerminalNode *> JazykParser::ChainedAssignmentContext::IDENTIFIER() {
  return getTokens(JazykParser::IDENTIFIER);
}

tree::TerminalNode* JazykParser::ChainedAssignmentContext::IDENTIFIER(size_t i) {
  return getToken(JazykParser::IDENTIFIER, i);
}

std::vector<tree::TerminalNode *> JazykParser::ChainedAssignmentContext::JE() {
  return getTokens(JazykParser::JE);
}

tree::TerminalNode* JazykParser::ChainedAssignmentContext::JE(size_t i) {
  return getToken(JazykParser::JE, i);
}

JazykParser::ExpressionContext* JazykParser::ChainedAssignmentContext::expression() {
  return getRuleContext<JazykParser::ExpressionContext>(0);
}


size_t JazykParser::ChainedAssignmentContext::getRuleIndex() const {
  return JazykParser::RuleChainedAssignment;
}


std::any JazykParser::ChainedAssignmentContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<JazykVisitor*>(visitor))
    return parserVisitor->visitChainedAssignment(this);
  else
    return visitor->visitChildren(this);
}

JazykParser::ChainedAssignmentContext* JazykParser::chainedAssignment() {
  ChainedAssignmentContext *_localctx = _tracker.createInstance<ChainedAssignmentContext>(_ctx, getState());
  enterRule(_localctx, 12, JazykParser::RuleChainedAssignment);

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
    setState(135);
    match(JazykParser::IDENTIFIER);
    setState(138); 
    _errHandler->sync(this);
    alt = 1;
    do {
      switch (alt) {
        case 1: {
              setState(136);
              match(JazykParser::JE);
              setState(137);
              match(JazykParser::IDENTIFIER);
              break;
            }

      default:
        throw NoViableAltException(this);
      }
      setState(140); 
      _errHandler->sync(this);
      alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 6, _ctx);
    } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
    setState(142);
    match(JazykParser::JE);
    setState(143);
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
  enterRule(_localctx, 14, JazykParser::RuleMultipleAssignment);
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
    setState(145);
    match(JazykParser::IDENTIFIER);
    setState(148); 
    _errHandler->sync(this);
    _la = _input->LA(1);
    do {
      setState(146);
      match(JazykParser::COMMA);
      setState(147);
      match(JazykParser::IDENTIFIER);
      setState(150); 
      _errHandler->sync(this);
      _la = _input->LA(1);
    } while (_la == JazykParser::COMMA);
    setState(152);
    match(JazykParser::JE);
    setState(153);
    expression();
    setState(156); 
    _errHandler->sync(this);
    _la = _input->LA(1);
    do {
      setState(154);
      match(JazykParser::COMMA);
      setState(155);
      expression();
      setState(158); 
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
  enterRule(_localctx, 16, JazykParser::RuleIfStatement);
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
    setState(160);
    match(JazykParser::POKUD);
    setState(161);
    expression();
    setState(162);
    match(JazykParser::PAK);
    setState(166);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == JazykParser::SEMICOLON

    || _la == JazykParser::NEWLINE) {
      setState(163);
      separators();
      setState(168);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(169);
    statementList();
    setState(178);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == JazykParser::JINAK) {
      setState(170);
      match(JazykParser::JINAK);
      setState(174);
      _errHandler->sync(this);
      _la = _input->LA(1);
      while (_la == JazykParser::SEMICOLON

      || _la == JazykParser::NEWLINE) {
        setState(171);
        separators();
        setState(176);
        _errHandler->sync(this);
        _la = _input->LA(1);
      }
      setState(177);
      statementList();
    }
    setState(180);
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
  enterRule(_localctx, 18, JazykParser::RuleWhileStatement);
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
    setState(182);
    match(JazykParser::DOKUD);
    setState(183);
    expression();
    setState(184);
    match(JazykParser::DELEJ);
    setState(188);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == JazykParser::SEMICOLON

    || _la == JazykParser::NEWLINE) {
      setState(185);
      separators();
      setState(190);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(191);
    statementList();
    setState(192);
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
  enterRule(_localctx, 20, JazykParser::RuleForStatement);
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
    setState(194);
    match(JazykParser::PRO);
    setState(195);
    match(JazykParser::IDENTIFIER);
    setState(196);
    match(JazykParser::OD);
    setState(197);
    expression();
    setState(198);
    match(JazykParser::DO);
    setState(199);
    expression();
    setState(200);
    match(JazykParser::DELEJ);
    setState(204);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == JazykParser::SEMICOLON

    || _la == JazykParser::NEWLINE) {
      setState(201);
      separators();
      setState(206);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(207);
    statementList();
    setState(208);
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
  enterRule(_localctx, 22, JazykParser::RuleRepeatUntilStatement);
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
    setState(210);
    match(JazykParser::OPAKUJ);
    setState(214);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == JazykParser::SEMICOLON

    || _la == JazykParser::NEWLINE) {
      setState(211);
      separators();
      setState(216);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(217);
    statementList();
    setState(218);
    match(JazykParser::DOKUD);
    setState(219);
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
  enterRule(_localctx, 24, JazykParser::RuleDoWhileStatement);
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
    setState(221);
    match(JazykParser::DELEJ);
    setState(225);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == JazykParser::SEMICOLON

    || _la == JazykParser::NEWLINE) {
      setState(222);
      separators();
      setState(227);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(228);
    statementList();
    setState(229);
    match(JazykParser::DOKUD);
    setState(230);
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
  enterRule(_localctx, 26, JazykParser::RuleSwitchStatement);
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
    setState(232);
    match(JazykParser::VYBER);
    setState(233);
    expression();
    setState(237);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == JazykParser::SEMICOLON

    || _la == JazykParser::NEWLINE) {
      setState(234);
      separators();
      setState(239);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(241); 
    _errHandler->sync(this);
    _la = _input->LA(1);
    do {
      setState(240);
      caseClause();
      setState(243); 
      _errHandler->sync(this);
      _la = _input->LA(1);
    } while (_la == JazykParser::PRIPAD);
    setState(254);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == JazykParser::JINAK) {
      setState(245);
      match(JazykParser::JINAK);
      setState(246);
      match(JazykParser::DVOJBODKA);
      setState(250);
      _errHandler->sync(this);
      _la = _input->LA(1);
      while (_la == JazykParser::SEMICOLON

      || _la == JazykParser::NEWLINE) {
        setState(247);
        separators();
        setState(252);
        _errHandler->sync(this);
        _la = _input->LA(1);
      }
      setState(253);
      statementList();
    }
    setState(256);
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
  enterRule(_localctx, 28, JazykParser::RuleCaseClause);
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
    setState(258);
    match(JazykParser::PRIPAD);
    setState(259);
    match(JazykParser::INTEGER);
    setState(260);
    match(JazykParser::DVOJBODKA);
    setState(264);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == JazykParser::SEMICOLON

    || _la == JazykParser::NEWLINE) {
      setState(261);
      separators();
      setState(266);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(267);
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
  enterRule(_localctx, 30, JazykParser::RuleStatementList);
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
    setState(278);
    _errHandler->sync(this);
    alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 22, _ctx);
    while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER) {
      if (alt == 1) {
        setState(269);
        statement();
        setState(273);
        _errHandler->sync(this);
        _la = _input->LA(1);
        while (_la == JazykParser::SEMICOLON

        || _la == JazykParser::NEWLINE) {
          setState(270);
          separators();
          setState(275);
          _errHandler->sync(this);
          _la = _input->LA(1);
        } 
      }
      setState(280);
      _errHandler->sync(this);
      alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 22, _ctx);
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
  enterRule(_localctx, 32, JazykParser::RuleReadStatement);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(281);
    match(JazykParser::PRECTI);
    setState(282);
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
  enterRule(_localctx, 34, JazykParser::RuleWriteStatement);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(284);
    match(JazykParser::VYPIS);
    setState(285);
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

tree::TerminalNode* JazykParser::ProcedureDeclarationContext::LPAREN() {
  return getToken(JazykParser::LPAREN, 0);
}

tree::TerminalNode* JazykParser::ProcedureDeclarationContext::RPAREN() {
  return getToken(JazykParser::RPAREN, 0);
}

tree::TerminalNode* JazykParser::ProcedureDeclarationContext::VRACI() {
  return getToken(JazykParser::VRACI, 0);
}

JazykParser::TypeContext* JazykParser::ProcedureDeclarationContext::type() {
  return getRuleContext<JazykParser::TypeContext>(0);
}

std::vector<JazykParser::SeparatorsContext *> JazykParser::ProcedureDeclarationContext::separators() {
  return getRuleContexts<JazykParser::SeparatorsContext>();
}

JazykParser::SeparatorsContext* JazykParser::ProcedureDeclarationContext::separators(size_t i) {
  return getRuleContext<JazykParser::SeparatorsContext>(i);
}

JazykParser::ParameterListContext* JazykParser::ProcedureDeclarationContext::parameterList() {
  return getRuleContext<JazykParser::ParameterListContext>(0);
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
  enterRule(_localctx, 36, JazykParser::RuleProcedureDeclaration);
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
    setState(287);
    match(JazykParser::PROCEDURA);
    setState(288);
    match(JazykParser::IDENTIFIER);
    setState(294);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == JazykParser::LPAREN) {
      setState(289);
      match(JazykParser::LPAREN);
      setState(291);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == JazykParser::CELOCISSELNA

      || _la == JazykParser::LOGICKA) {
        setState(290);
        parameterList();
      }
      setState(293);
      match(JazykParser::RPAREN);
    }
    setState(298);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == JazykParser::VRACI) {
      setState(296);
      match(JazykParser::VRACI);
      setState(297);
      type();
    }
    setState(303);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == JazykParser::SEMICOLON

    || _la == JazykParser::NEWLINE) {
      setState(300);
      separators();
      setState(305);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(306);
    statementList();
    setState(307);
    match(JazykParser::KONEC);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ReturnStatementContext ------------------------------------------------------------------

JazykParser::ReturnStatementContext::ReturnStatementContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* JazykParser::ReturnStatementContext::VRAT() {
  return getToken(JazykParser::VRAT, 0);
}

JazykParser::ExpressionContext* JazykParser::ReturnStatementContext::expression() {
  return getRuleContext<JazykParser::ExpressionContext>(0);
}


size_t JazykParser::ReturnStatementContext::getRuleIndex() const {
  return JazykParser::RuleReturnStatement;
}


std::any JazykParser::ReturnStatementContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<JazykVisitor*>(visitor))
    return parserVisitor->visitReturnStatement(this);
  else
    return visitor->visitChildren(this);
}

JazykParser::ReturnStatementContext* JazykParser::returnStatement() {
  ReturnStatementContext *_localctx = _tracker.createInstance<ReturnStatementContext>(_ctx, getState());
  enterRule(_localctx, 38, JazykParser::RuleReturnStatement);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(309);
    match(JazykParser::VRAT);
    setState(310);
    expression();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ParameterListContext ------------------------------------------------------------------

JazykParser::ParameterListContext::ParameterListContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<JazykParser::ParameterDeclarationContext *> JazykParser::ParameterListContext::parameterDeclaration() {
  return getRuleContexts<JazykParser::ParameterDeclarationContext>();
}

JazykParser::ParameterDeclarationContext* JazykParser::ParameterListContext::parameterDeclaration(size_t i) {
  return getRuleContext<JazykParser::ParameterDeclarationContext>(i);
}

std::vector<tree::TerminalNode *> JazykParser::ParameterListContext::COMMA() {
  return getTokens(JazykParser::COMMA);
}

tree::TerminalNode* JazykParser::ParameterListContext::COMMA(size_t i) {
  return getToken(JazykParser::COMMA, i);
}


size_t JazykParser::ParameterListContext::getRuleIndex() const {
  return JazykParser::RuleParameterList;
}


std::any JazykParser::ParameterListContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<JazykVisitor*>(visitor))
    return parserVisitor->visitParameterList(this);
  else
    return visitor->visitChildren(this);
}

JazykParser::ParameterListContext* JazykParser::parameterList() {
  ParameterListContext *_localctx = _tracker.createInstance<ParameterListContext>(_ctx, getState());
  enterRule(_localctx, 40, JazykParser::RuleParameterList);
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
    setState(312);
    parameterDeclaration();
    setState(317);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == JazykParser::COMMA) {
      setState(313);
      match(JazykParser::COMMA);
      setState(314);
      parameterDeclaration();
      setState(319);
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

//----------------- ParameterDeclarationContext ------------------------------------------------------------------

JazykParser::ParameterDeclarationContext::ParameterDeclarationContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

JazykParser::TypeContext* JazykParser::ParameterDeclarationContext::type() {
  return getRuleContext<JazykParser::TypeContext>(0);
}

tree::TerminalNode* JazykParser::ParameterDeclarationContext::IDENTIFIER() {
  return getToken(JazykParser::IDENTIFIER, 0);
}


size_t JazykParser::ParameterDeclarationContext::getRuleIndex() const {
  return JazykParser::RuleParameterDeclaration;
}


std::any JazykParser::ParameterDeclarationContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<JazykVisitor*>(visitor))
    return parserVisitor->visitParameterDeclaration(this);
  else
    return visitor->visitChildren(this);
}

JazykParser::ParameterDeclarationContext* JazykParser::parameterDeclaration() {
  ParameterDeclarationContext *_localctx = _tracker.createInstance<ParameterDeclarationContext>(_ctx, getState());
  enterRule(_localctx, 42, JazykParser::RuleParameterDeclaration);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(320);
    type();
    setState(321);
    match(JazykParser::IDENTIFIER);
   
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

tree::TerminalNode* JazykParser::ProcedureCallContext::LPAREN() {
  return getToken(JazykParser::LPAREN, 0);
}

tree::TerminalNode* JazykParser::ProcedureCallContext::RPAREN() {
  return getToken(JazykParser::RPAREN, 0);
}

JazykParser::ArgumentListContext* JazykParser::ProcedureCallContext::argumentList() {
  return getRuleContext<JazykParser::ArgumentListContext>(0);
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
  enterRule(_localctx, 44, JazykParser::RuleProcedureCall);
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
    setState(323);
    match(JazykParser::ZAVOLEJ);
    setState(324);
    match(JazykParser::IDENTIFIER);
    setState(330);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == JazykParser::LPAREN) {
      setState(325);
      match(JazykParser::LPAREN);
      setState(327);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if ((((_la & ~ 0x3fULL) == 0) &&
        ((1ULL << _la) & 106798669365248) != 0)) {
        setState(326);
        argumentList();
      }
      setState(329);
      match(JazykParser::RPAREN);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- FunctionCallContext ------------------------------------------------------------------

JazykParser::FunctionCallContext::FunctionCallContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* JazykParser::FunctionCallContext::IDENTIFIER() {
  return getToken(JazykParser::IDENTIFIER, 0);
}

tree::TerminalNode* JazykParser::FunctionCallContext::LPAREN() {
  return getToken(JazykParser::LPAREN, 0);
}

tree::TerminalNode* JazykParser::FunctionCallContext::RPAREN() {
  return getToken(JazykParser::RPAREN, 0);
}

JazykParser::ArgumentListContext* JazykParser::FunctionCallContext::argumentList() {
  return getRuleContext<JazykParser::ArgumentListContext>(0);
}


size_t JazykParser::FunctionCallContext::getRuleIndex() const {
  return JazykParser::RuleFunctionCall;
}


std::any JazykParser::FunctionCallContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<JazykVisitor*>(visitor))
    return parserVisitor->visitFunctionCall(this);
  else
    return visitor->visitChildren(this);
}

JazykParser::FunctionCallContext* JazykParser::functionCall() {
  FunctionCallContext *_localctx = _tracker.createInstance<FunctionCallContext>(_ctx, getState());
  enterRule(_localctx, 46, JazykParser::RuleFunctionCall);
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
    setState(332);
    match(JazykParser::IDENTIFIER);
    setState(333);
    match(JazykParser::LPAREN);
    setState(335);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & 106798669365248) != 0)) {
      setState(334);
      argumentList();
    }
    setState(337);
    match(JazykParser::RPAREN);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ArgumentListContext ------------------------------------------------------------------

JazykParser::ArgumentListContext::ArgumentListContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<JazykParser::ExpressionContext *> JazykParser::ArgumentListContext::expression() {
  return getRuleContexts<JazykParser::ExpressionContext>();
}

JazykParser::ExpressionContext* JazykParser::ArgumentListContext::expression(size_t i) {
  return getRuleContext<JazykParser::ExpressionContext>(i);
}

std::vector<tree::TerminalNode *> JazykParser::ArgumentListContext::COMMA() {
  return getTokens(JazykParser::COMMA);
}

tree::TerminalNode* JazykParser::ArgumentListContext::COMMA(size_t i) {
  return getToken(JazykParser::COMMA, i);
}


size_t JazykParser::ArgumentListContext::getRuleIndex() const {
  return JazykParser::RuleArgumentList;
}


std::any JazykParser::ArgumentListContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<JazykVisitor*>(visitor))
    return parserVisitor->visitArgumentList(this);
  else
    return visitor->visitChildren(this);
}

JazykParser::ArgumentListContext* JazykParser::argumentList() {
  ArgumentListContext *_localctx = _tracker.createInstance<ArgumentListContext>(_ctx, getState());
  enterRule(_localctx, 48, JazykParser::RuleArgumentList);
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
    setState(339);
    expression();
    setState(344);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == JazykParser::COMMA) {
      setState(340);
      match(JazykParser::COMMA);
      setState(341);
      expression();
      setState(346);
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
  enterRule(_localctx, 50, JazykParser::RuleExpression);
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
    setState(347);
    logicalOr();
    setState(353);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == JazykParser::QUESTION) {
      setState(348);
      match(JazykParser::QUESTION);
      setState(349);
      expression();
      setState(350);
      match(JazykParser::DVOJBODKA);
      setState(351);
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
  enterRule(_localctx, 52, JazykParser::RuleLogicalOr);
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
    setState(355);
    logicalAnd();
    setState(360);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == JazykParser::NEBO) {
      setState(356);
      match(JazykParser::NEBO);
      setState(357);
      logicalAnd();
      setState(362);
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
  enterRule(_localctx, 54, JazykParser::RuleLogicalAnd);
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
    setState(363);
    comparison();
    setState(368);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == JazykParser::A) {
      setState(364);
      match(JazykParser::A);
      setState(365);
      comparison();
      setState(370);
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
  enterRule(_localctx, 56, JazykParser::RuleComparison);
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
    setState(371);
    additive();
    setState(374);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & 4227858432) != 0)) {
      setState(372);
      _la = _input->LA(1);
      if (!((((_la & ~ 0x3fULL) == 0) &&
        ((1ULL << _la) & 4227858432) != 0))) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      setState(373);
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
  enterRule(_localctx, 58, JazykParser::RuleAdditive);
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
    setState(376);
    multiplicative();
    setState(381);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == JazykParser::PLUS

    || _la == JazykParser::MINUS) {
      setState(377);
      _la = _input->LA(1);
      if (!(_la == JazykParser::PLUS

      || _la == JazykParser::MINUS)) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      setState(378);
      multiplicative();
      setState(383);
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
  enterRule(_localctx, 60, JazykParser::RuleMultiplicative);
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
    setState(384);
    unary();
    setState(389);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == JazykParser::KRAT

    || _la == JazykParser::DELENO) {
      setState(385);
      _la = _input->LA(1);
      if (!(_la == JazykParser::KRAT

      || _la == JazykParser::DELENO)) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      setState(386);
      unary();
      setState(391);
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
  enterRule(_localctx, 62, JazykParser::RuleUnary);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(397);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case JazykParser::NE: {
        enterOuterAlt(_localctx, 1);
        setState(392);
        match(JazykParser::NE);
        setState(393);
        unary();
        break;
      }

      case JazykParser::MINUS: {
        enterOuterAlt(_localctx, 2);
        setState(394);
        match(JazykParser::MINUS);
        setState(395);
        unary();
        break;
      }

      case JazykParser::PRAVDA:
      case JazykParser::NEPRAVDA:
      case JazykParser::LPAREN:
      case JazykParser::INTEGER:
      case JazykParser::IDENTIFIER: {
        enterOuterAlt(_localctx, 3);
        setState(396);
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

JazykParser::FunctionCallContext* JazykParser::PrimaryContext::functionCall() {
  return getRuleContext<JazykParser::FunctionCallContext>(0);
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
  enterRule(_localctx, 64, JazykParser::RulePrimary);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(408);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 39, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(399);
      match(JazykParser::INTEGER);
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(400);
      match(JazykParser::PRAVDA);
      break;
    }

    case 3: {
      enterOuterAlt(_localctx, 3);
      setState(401);
      match(JazykParser::NEPRAVDA);
      break;
    }

    case 4: {
      enterOuterAlt(_localctx, 4);
      setState(402);
      functionCall();
      break;
    }

    case 5: {
      enterOuterAlt(_localctx, 5);
      setState(403);
      match(JazykParser::IDENTIFIER);
      break;
    }

    case 6: {
      enterOuterAlt(_localctx, 6);
      setState(404);
      match(JazykParser::LPAREN);
      setState(405);
      expression();
      setState(406);
      match(JazykParser::RPAREN);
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
  enterRule(_localctx, 66, JazykParser::RuleSeparators);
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
    setState(411); 
    _errHandler->sync(this);
    alt = 1;
    do {
      switch (alt) {
        case 1: {
              setState(410);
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
      setState(413); 
      _errHandler->sync(this);
      alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 40, _ctx);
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
