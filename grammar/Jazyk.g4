grammar Jazyk;

// ============================================================
// Parser rules
// ============================================================

program
    : separators* (statement separators*)* EOF
    ;

statement
    : variableDeclaration
    | constantDeclaration
    | assignment
    | ifStatement
    | whileStatement
    | readStatement
    | writeStatement
    ;

variableDeclaration
    : type PROMENNA IDENTIFIER JE expression
    ;

constantDeclaration
    : type KONSTANTA IDENTIFIER JE expression
    ;

type
    : CELOCISSELNA
    | LOGICKA
    ;

assignment
    : IDENTIFIER JE expression
    ;

ifStatement
    : POKUD expression PAK separators*
      statementList
      (JINAK separators* statementList)?
      KONEC
    ;

whileStatement
    : DOKUD expression DELEJ separators*
      statementList
      KONEC
    ;

statementList
    : (statement separators*)*
    ;

readStatement
    : PRECTI IDENTIFIER
    ;

writeStatement
    : VYPIS expression
    ;

// -------------------- Expressions ---------------------------

expression
    : logicalOr
    ;

logicalOr
    : logicalAnd (NEBO logicalAnd)*
    ;

logicalAnd
    : comparison (A comparison)*
    ;

comparison
    : additive
      (
          (JE_ROVNO
          | NENI_ROVNO
          | JE_VETSI_NEZ
          | JE_MENSI_NEZ
          | JE_VETSI_NEBO_ROVNO
          | JE_MENSI_NEBO_ROVNO)
          additive
      )?
    ;

additive
    : multiplicative ((PLUS | MINUS) multiplicative)*
    ;

multiplicative
    : unary ((KRAT | DELENO) unary)*
    ;

unary
    : NE unary
    | MINUS unary
    | primary
    ;

primary
    : INTEGER
    | PRAVDA
    | NEPRAVDA
    | IDENTIFIER
    | LPAREN expression RPAREN
    ;

// -------------------- Separators ----------------------------

separators
    : (NEWLINE | SEMICOLON)+
    ;

// ============================================================
// Lexer rules
// ============================================================

// Keywords
CELOCISSELNA : 'celočíselná';
LOGICKA      : 'logická';
PROMENNA     : 'proměnná';
KONSTANTA    : 'konstanta';

POKUD        : 'pokud';
PAK          : 'pak';
JINAK        : 'jinak';
DOKUD        : 'dokud';
DELEJ        : 'dělej';
KONEC        : 'konec';

PRECTI       : 'přečti';
VYPIS        : 'vypiš';

PRAVDA       : 'pravda';
NEPRAVDA     : 'nepravda';

// Multi-word operators.
// Longer tokens must be defined before shorter competing tokens.
JE_VETSI_NEBO_ROVNO : 'je větší nebo rovno';
JE_MENSI_NEBO_ROVNO : 'je menší nebo rovno';
JE_VETSI_NEZ        : 'je větší než';
JE_MENSI_NEZ        : 'je menší než';
JE_ROVNO            : 'je rovno';
NENI_ROVNO          : 'není rovno';

PLUS         : 'plus';
MINUS        : 'mínus';
KRAT         : 'krát';
DELENO       : 'děleno';

NEBO         : 'nebo';
NE           : 'ne';
A            : 'a';

JE           : 'je';

// Punctuation
LPAREN       : '(';
RPAREN       : ')';
SEMICOLON    : ';';

// Literals
INTEGER      : [0-9]+;

// Identifiers support Czech diacritics.
IDENTIFIER
    : [a-zA-Z_áčďéěíňóřšťúůýžÁČĎÉĚÍŇÓŘŠŤÚŮÝŽ]
      [a-zA-Z_0-9áčďéěíňóřšťúůýžÁČĎÉĚÍŇÓŘŠŤÚŮÝŽ]*
    ;

// Comments
COMMENT
    : '#' ~[\r\n]* -> skip
    ;

// Newlines must remain visible to the parser.
NEWLINE
    : '\r'? '\n'
    ;

// Other whitespace is ignored.
WS
    : [ \t]+ -> skip
    ;

