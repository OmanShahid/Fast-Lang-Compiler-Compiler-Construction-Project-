
/* A Bison parser, made by GNU Bison 2.4.1.  */

/* Skeleton implementation for Bison's Yacc-like parsers in C
   
      Copyright (C) 1984, 1989, 1990, 2000, 2001, 2002, 2003, 2004, 2005, 2006
   Free Software Foundation, Inc.
   
   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.
   
   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.
   
   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <http://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.
   
   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* C LALR(1) parser skeleton written by Richard Stallman, by
   simplifying the original so-called "semantic" parser.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output.  */
#define YYBISON 1

/* Bison version.  */
#define YYBISON_VERSION "2.4.1"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1

/* Using locations.  */
#define YYLSP_NEEDED 0



/* Copy the first part of user declarations.  */

/* Line 189 of yacc.c  */
#line 1 "fast_lang.y"

#include <iostream>
#include <string>
#include <vector>
#include <cstring>
#include <cstdlib>
#include <fstream>
#include "ast.h"

std::string currentDeclType;


extern int yylex();
extern FILE* yyin;
extern int lineNum;

void yyerror(const char* s);

// Symbol table and code generation
std::vector<std::string> threeAddressCode;
int tempVarCounter = 0;
int labelCounter = 0;
int parameterCount = 0;

// Helper functions for 3-address code generation
std::string newTemp() {
    return "t" + std::to_string(tempVarCounter++);
}

std::string newLabel() {
    return "L" + std::to_string(labelCounter++);
}

// Symbol table structure
struct SymbolInfo {
    std::string name;
    std::string type;
    bool isFunction;
    std::vector<std::string> paramTypes;
};

std::vector<SymbolInfo> symbolTable;
bool hasMainFunction = false;
std::string currentFunctionType;

// Symbol table functions
bool addSymbol(const std::string& name, const std::string& type, bool isFunction = false) {
    for (const auto& symbol : symbolTable) {
        if (symbol.name == name) {
            return false; // Symbol already exists
        }
    }
    symbolTable.push_back({name, type, isFunction});
    return true;
}

SymbolInfo* findSymbol(const std::string& name) {
    for (auto& symbol : symbolTable) {
        if (symbol.name == name) {
            return &symbol;
        }
    }
    return nullptr;
}

// For tracking type information during parsing
std::string exprType;

// Store labels for control structures
struct LoopLabels {
    std::string startLabel;
    std::string endLabel;
};

std::vector<LoopLabels> loopLabelsStack;


/* Line 189 of yacc.c  */
#line 151 "fast_lang.tab.c"

/* Enabling traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif

/* Enabling verbose error messages.  */
#ifdef YYERROR_VERBOSE
# undef YYERROR_VERBOSE
# define YYERROR_VERBOSE 1
#else
# define YYERROR_VERBOSE 0
#endif

/* Enabling the token table.  */
#ifndef YYTOKEN_TABLE
# define YYTOKEN_TABLE 0
#endif


/* Tokens.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
   /* Put the tokens into the symbol table, so that GDB and other debuggers
      know about them.  */
   enum yytokentype {
     INT = 258,
     BOOL = 259,
     STRING = 260,
     CHAR = 261,
     VOID = 262,
     IF = 263,
     ELSE = 264,
     WHILE = 265,
     RETURN = 266,
     PRINT = 267,
     SCAN = 268,
     MAIN = 269,
     ASSIGN = 270,
     LE = 271,
     GE = 272,
     EQ = 273,
     NE = 274,
     AND = 275,
     OR = 276,
     NOT = 277,
     ERROR = 278,
     INT_LITERAL = 279,
     BOOL_LITERAL = 280,
     STRING_LITERAL = 281,
     CHAR_LITERAL = 282,
     ID = 283,
     UNARY_MINUS = 284
   };
#endif



#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
typedef union YYSTYPE
{

/* Line 214 of yacc.c  */
#line 78 "fast_lang.y"

    int int_val;
    bool bool_val;
    char char_val;
    char* str_val;
    char* id;
    char* expr_val;
    char* type;
    int op_val;



/* Line 214 of yacc.c  */
#line 229 "fast_lang.tab.c"
} YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
#endif


/* Copy the second part of user declarations.  */


/* Line 264 of yacc.c  */
#line 241 "fast_lang.tab.c"

#ifdef short
# undef short
#endif

#ifdef YYTYPE_UINT8
typedef YYTYPE_UINT8 yytype_uint8;
#else
typedef unsigned char yytype_uint8;
#endif

#ifdef YYTYPE_INT8
typedef YYTYPE_INT8 yytype_int8;
#elif (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
typedef signed char yytype_int8;
#else
typedef short int yytype_int8;
#endif

#ifdef YYTYPE_UINT16
typedef YYTYPE_UINT16 yytype_uint16;
#else
typedef unsigned short int yytype_uint16;
#endif

#ifdef YYTYPE_INT16
typedef YYTYPE_INT16 yytype_int16;
#else
typedef short int yytype_int16;
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif ! defined YYSIZE_T && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned int
# endif
#endif

#define YYSIZE_MAXIMUM ((YYSIZE_T) -1)

#ifndef YY_
# if YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(msgid) dgettext ("bison-runtime", msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(msgid) msgid
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YYUSE(e) ((void) (e))
#else
# define YYUSE(e) /* empty */
#endif

/* Identity function, used to suppress warnings about constant conditions.  */
#ifndef lint
# define YYID(n) (n)
#else
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static int
YYID (int yyi)
#else
static int
YYID (yyi)
    int yyi;
#endif
{
  return yyi;
}
#endif

#if ! defined yyoverflow || YYERROR_VERBOSE

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_USE_ALLOCA
#  if YYSTACK_USE_ALLOCA
#   ifdef __GNUC__
#    define YYSTACK_ALLOC __builtin_alloca
#   elif defined __BUILTIN_VA_ARG_INCR
#    include <alloca.h> /* INFRINGES ON USER NAME SPACE */
#   elif defined _AIX
#    define YYSTACK_ALLOC __alloca
#   elif defined _MSC_VER
#    include <malloc.h> /* INFRINGES ON USER NAME SPACE */
#    define alloca _alloca
#   else
#    define YYSTACK_ALLOC alloca
#    if ! defined _ALLOCA_H && ! defined _STDLIB_H && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#     ifndef _STDLIB_H
#      define _STDLIB_H 1
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's `empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (YYID (0))
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2006 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM YYSIZE_MAXIMUM
#  endif
#  if (defined __cplusplus && ! defined _STDLIB_H \
       && ! ((defined YYMALLOC || defined malloc) \
	     && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef _STDLIB_H
#    define _STDLIB_H 1
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined _STDLIB_H && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined _STDLIB_H && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* ! defined yyoverflow || YYERROR_VERBOSE */


#if (! defined yyoverflow \
     && (! defined __cplusplus \
	 || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yytype_int16 yyss_alloc;
  YYSTYPE yyvs_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (sizeof (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (sizeof (yytype_int16) + sizeof (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

/* Copy COUNT objects from FROM to TO.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(To, From, Count) \
      __builtin_memcpy (To, From, (Count) * sizeof (*(From)))
#  else
#   define YYCOPY(To, From, Count)		\
      do					\
	{					\
	  YYSIZE_T yyi;				\
	  for (yyi = 0; yyi < (Count); yyi++)	\
	    (To)[yyi] = (From)[yyi];		\
	}					\
      while (YYID (0))
#  endif
# endif

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)				\
    do									\
      {									\
	YYSIZE_T yynewbytes;						\
	YYCOPY (&yyptr->Stack_alloc, Stack, yysize);			\
	Stack = &yyptr->Stack_alloc;					\
	yynewbytes = yystacksize * sizeof (*Stack) + YYSTACK_GAP_MAXIMUM; \
	yyptr += yynewbytes / sizeof (*yyptr);				\
      }									\
    while (YYID (0))

#endif

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  3
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   162

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  43
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  48
/* YYNRULES -- Number of rules.  */
#define YYNRULES  99
/* YYNRULES -- Number of states.  */
#define YYNSTATES  155

/* YYTRANSLATE(YYLEX) -- Bison symbol number corresponding to YYLEX.  */
#define YYUNDEFTOK  2
#define YYMAXUTOK   284

#define YYTRANSLATE(YYX)						\
  ((unsigned int) (YYX) <= YYMAXUTOK ? yytranslate[YYX] : YYUNDEFTOK)

/* YYTRANSLATE[YYLEX] -- Bison symbol number corresponding to YYLEX.  */
static const yytype_uint8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,    35,     2,     2,
      37,    38,    33,    31,    39,    32,     2,    34,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,    42,
      29,     2,    30,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    40,     2,    41,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    36
};

#if YYDEBUG
/* YYPRHS[YYN] -- Index of the first RHS symbol of rule number YYN in
   YYRHS.  */
static const yytype_uint16 yyprhs[] =
{
       0,     0,     3,     6,     8,    10,    11,    18,    21,    22,
      23,    31,    33,    35,    37,    39,    41,    43,    45,    46,
      48,    52,    55,    60,    63,    64,    68,    70,    74,    76,
      80,    83,    84,    86,    88,    90,    92,    94,    96,   101,
     102,   112,   113,   121,   123,   125,   126,   127,   137,   139,
     141,   143,   144,   145,   146,   154,   155,   159,   162,   164,
     166,   172,   178,   182,   184,   188,   190,   193,   195,   199,
     201,   203,   205,   207,   209,   211,   213,   217,   219,   221,
     223,   227,   229,   231,   233,   235,   238,   240,   242,   244,
     246,   248,   250,   252,   256,   257,   263,   265,   266,   270
};

/* YYRHS -- A `-1'-separated list of the rules' RHS.  */
static const yytype_int8 yyrhs[] =
{
      44,     0,    -1,    48,    46,    -1,     3,    -1,     7,    -1,
      -1,    45,    14,    37,    38,    47,    55,    -1,    48,    49,
      -1,    -1,    -1,    45,    28,    50,    37,    52,    38,    55,
      -1,     7,    -1,    51,    -1,     3,    -1,     4,    -1,     5,
      -1,     6,    -1,    53,    -1,    -1,    54,    -1,    53,    39,
      54,    -1,    51,    28,    -1,    40,    56,    60,    41,    -1,
      57,    56,    -1,    -1,    51,    58,    42,    -1,    59,    -1,
      59,    39,    58,    -1,    28,    -1,    28,    15,    76,    -1,
      61,    60,    -1,    -1,    62,    -1,    55,    -1,    63,    -1,
      69,    -1,    72,    -1,    73,    -1,    28,    15,    76,    42,
      -1,    -1,     8,    37,    76,    38,    66,     9,    66,    64,
      66,    -1,    -1,     8,    37,    76,    38,    66,    65,    61,
      -1,    62,    -1,    55,    -1,    -1,    -1,     8,    37,    76,
      38,    67,    66,     9,    68,    66,    -1,    69,    -1,    72,
      -1,    73,    -1,    -1,    -1,    -1,    10,    70,    37,    76,
      38,    71,    61,    -1,    -1,    11,    76,    42,    -1,    11,
      42,    -1,    74,    -1,    75,    -1,    12,    37,    76,    38,
      42,    -1,    13,    37,    28,    38,    42,    -1,    76,    21,
      77,    -1,    77,    -1,    77,    20,    78,    -1,    78,    -1,
      22,    78,    -1,    79,    -1,    81,    80,    81,    -1,    81,
      -1,    29,    -1,    30,    -1,    16,    -1,    17,    -1,    18,
      -1,    19,    -1,    81,    82,    83,    -1,    83,    -1,    31,
      -1,    32,    -1,    83,    84,    85,    -1,    85,    -1,    33,
      -1,    34,    -1,    35,    -1,    32,    86,    -1,    86,    -1,
      24,    -1,    25,    -1,    26,    -1,    27,    -1,    87,    -1,
      28,    -1,    37,    76,    38,    -1,    -1,    28,    37,    88,
      89,    38,    -1,    90,    -1,    -1,    90,    39,    76,    -1,
      76,    -1
};

/* YYRLINE[YYN] -- source line where rule number YYN was defined.  */
static const yytype_uint16 yyrline[] =
{
       0,   122,   122,   129,   130,   133,   133,   145,   146,   149,
     149,   162,   163,   166,   167,   168,   169,   172,   173,   176,
     177,   180,   189,   192,   193,   197,   203,   206,   211,   218,
     229,   230,   233,   234,   235,   236,   237,   238,   241,   252,
     252,   263,   263,   273,   274,   275,   280,   275,   287,   288,
     289,   290,   293,   297,   293,   306,   309,   312,   320,   320,
     322,   328,   340,   345,   348,   353,   356,   361,   364,   379,
     382,   383,   384,   385,   386,   387,   390,   395,   398,   399,
     402,   407,   410,   411,   412,   415,   420,   423,   428,   433,
     439,   444,   445,   454,   457,   457,   470,   471,   474,   479
};
#endif

#if YYDEBUG || YYERROR_VERBOSE || YYTOKEN_TABLE
/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "$end", "error", "$undefined", "INT", "BOOL", "STRING", "CHAR", "VOID",
  "IF", "ELSE", "WHILE", "RETURN", "PRINT", "SCAN", "MAIN", "ASSIGN", "LE",
  "GE", "EQ", "NE", "AND", "OR", "NOT", "ERROR", "INT_LITERAL",
  "BOOL_LITERAL", "STRING_LITERAL", "CHAR_LITERAL", "ID", "'<'", "'>'",
  "'+'", "'-'", "'*'", "'/'", "'%'", "UNARY_MINUS", "'('", "')'", "','",
  "'{'", "'}'", "';'", "$accept", "Program", "ReturnType", "MainFunction",
  "$@1", "FunctionDeclarations", "FunctionDecl", "$@2", "BaseType",
  "Parameters", "ParameterList", "Parameter", "CompoundStmt",
  "LocalDeclarations", "VarDeclaration", "IdList", "IdInit", "StmtList",
  "Statement", "ExprStmt", "SelectionStmt", "$@3", "$@4", "MatchedStmt",
  "$@5", "$@6", "IterationStmt", "$@7", "$@8", "ReturnStmt", "IOStmt",
  "PrintStmt", "ScanStmt", "Expression", "AndExpr", "NotExpr",
  "RelationalExpr", "RelOp", "AdditiveExpr", "AddOp", "MultExpr", "MultOp",
  "UnaryExpr", "Factor", "FunctionCall", "$@9", "Arguments",
  "ArgumentList", 0
};
#endif

# ifdef YYPRINT
/* YYTOKNUM[YYLEX-NUM] -- Internal token number corresponding to
   token YYLEX-NUM.  */
static const yytype_uint16 yytoknum[] =
{
       0,   256,   257,   258,   259,   260,   261,   262,   263,   264,
     265,   266,   267,   268,   269,   270,   271,   272,   273,   274,
     275,   276,   277,   278,   279,   280,   281,   282,   283,    60,
      62,    43,    45,    42,    47,    37,   284,    40,    41,    44,
     123,   125,    59
};
# endif

/* YYR1[YYN] -- Symbol number of symbol that rule YYN derives.  */
static const yytype_uint8 yyr1[] =
{
       0,    43,    44,    45,    45,    47,    46,    48,    48,    50,
      49,    45,    45,    51,    51,    51,    51,    52,    52,    53,
      53,    54,    55,    56,    56,    57,    58,    58,    59,    59,
      60,    60,    61,    61,    61,    61,    61,    61,    62,    64,
      63,    65,    63,    66,    66,    67,    68,    66,    66,    66,
      66,    66,    70,    71,    69,    69,    72,    72,    73,    73,
      74,    75,    76,    76,    77,    77,    78,    78,    79,    79,
      80,    80,    80,    80,    80,    80,    81,    81,    82,    82,
      83,    83,    84,    84,    84,    85,    85,    86,    86,    86,
      86,    86,    86,    86,    88,    87,    89,    89,    90,    90
};

/* YYR2[YYN] -- Number of symbols composing right hand side of rule YYN.  */
static const yytype_uint8 yyr2[] =
{
       0,     2,     2,     1,     1,     0,     6,     2,     0,     0,
       7,     1,     1,     1,     1,     1,     1,     1,     0,     1,
       3,     2,     4,     2,     0,     3,     1,     3,     1,     3,
       2,     0,     1,     1,     1,     1,     1,     1,     4,     0,
       9,     0,     7,     1,     1,     0,     0,     9,     1,     1,
       1,     0,     0,     0,     7,     0,     3,     2,     1,     1,
       5,     5,     3,     1,     3,     1,     2,     1,     3,     1,
       1,     1,     1,     1,     1,     1,     3,     1,     1,     1,
       3,     1,     1,     1,     1,     2,     1,     1,     1,     1,
       1,     1,     1,     3,     0,     5,     1,     0,     3,     1
};

/* YYDEFACT[STATE-NAME] -- Default rule to reduce with in state
   STATE-NUM when YYTABLE doesn't specify something else to do.  Zero
   means the default is an error.  */
static const yytype_uint8 yydefact[] =
{
       8,     0,     0,     1,     3,    14,    15,    16,     4,     0,
       2,     7,    12,     0,     9,     0,     0,     5,    18,     0,
      13,     0,     0,    17,    19,    24,     6,    21,     0,     0,
       0,    31,    24,    10,    20,    28,     0,    26,     0,    52,
       0,     0,     0,     0,    33,     0,    31,    32,    34,    35,
      36,    37,    58,    59,    23,     0,    25,     0,     0,     0,
       0,    87,    88,    89,    90,    92,     0,     0,    57,     0,
      63,    65,    67,    69,    77,    81,    86,    91,     0,     0,
       0,    22,    30,    29,    27,     0,     0,    66,    94,    85,
       0,     0,    56,     0,    72,    73,    74,    75,    70,    71,
      78,    79,     0,     0,    82,    83,    84,     0,     0,     0,
       0,    51,     0,    97,    93,    62,    64,    68,    76,    80,
       0,     0,    38,     0,    44,    43,    41,    48,    49,    50,
      53,    99,     0,    96,    60,    61,     0,    51,    55,    55,
      95,     0,     0,    39,    42,    54,    98,    45,    51,    51,
      40,     0,    46,    51,    47
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
      -1,     1,     9,    10,    19,     2,    11,    16,    21,    22,
      23,    24,   124,    31,    32,    36,    37,    45,    46,   125,
      48,   148,   138,   126,   149,   153,   127,    59,   139,   128,
     129,    52,    53,    69,    70,    71,    72,   102,    73,   103,
      74,   107,    75,    76,    77,   113,   132,   133
};

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
#define YYPACT_NINF -86
static const yytype_int16 yypact[] =
{
     -86,     6,    95,   -86,   -86,   -86,   -86,   -86,   -86,    53,
     -86,   -86,   -86,   -29,   -86,   -25,   -18,   -86,    90,    -3,
     -86,    -7,     1,     5,   -86,    90,   -86,   -86,    -3,    90,
      42,    18,    90,   -86,   -86,    63,    80,    52,    43,   -86,
      29,    91,    92,   115,   -86,    93,    18,   -86,   -86,   -86,
     -86,   -86,   -86,   -86,   -86,    99,   -86,    42,    99,    96,
      99,   -86,   -86,   -86,   -86,    98,    79,    99,   -86,   -17,
     112,   -86,   -86,    56,    49,   -86,   -86,   -86,    99,   114,
      99,   -86,   -86,   122,   -86,    -6,    99,   -86,   -86,   -86,
       3,    99,   -86,    99,   -86,   -86,   -86,   -86,   -86,   -86,
     -86,   -86,   113,   113,   -86,   -86,   -86,   113,    22,   106,
      -4,    37,    38,    99,   -86,   112,   -86,    58,    49,   -86,
     104,   105,   -86,   111,   -86,   -86,   140,   -86,   -86,   -86,
     -86,   122,   116,   117,   -86,   -86,    99,    37,    18,    18,
     -86,    99,    41,   -86,   -86,   -86,   122,   -86,    37,    37,
     -86,   142,   -86,    37,   -86
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
     -86,   -86,   -86,   -86,   -86,   -86,   -86,   -86,     8,   -86,
     -86,   123,   -19,   121,   -86,   100,   -86,   109,   -21,   -30,
     -86,   -86,   -86,   -85,   -86,   -86,   -28,   -86,   -86,   -26,
     -24,   -86,   -86,   -44,    67,   -58,   -86,   -86,    57,   -86,
      59,   -86,    54,    94,   -86,   -86,   -86,   -86
};

/* YYTABLE[YYPACT[STATE-NUM]].  What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule which
   number is the opposite.  If zero, do what YYDEFACT says.
   If YYTABLE_NINF, syntax error.  */
#define YYTABLE_NINF -1
static const yytype_uint8 yytable[] =
{
      26,    47,    87,    49,    91,    50,     3,    51,    15,    33,
      12,    83,    44,    17,    85,    91,    47,    91,    49,    18,
      50,    27,    51,    90,    91,    92,    38,    44,    39,    40,
      41,    42,   111,    30,   108,   116,   110,    25,   122,    28,
      30,   114,   112,    91,    29,   123,    43,    39,    40,    41,
      42,    60,   143,    61,    62,    63,    64,    65,    25,    91,
     120,    66,    91,   150,   151,    43,    67,    13,   154,   131,
      35,    68,    94,    95,    96,    97,   130,    25,    55,   147,
      58,    14,   104,   105,   106,    98,    99,   100,   101,   100,
     101,    57,   142,    20,     5,     6,     7,   146,     4,     5,
       6,     7,     8,    61,    62,    63,    64,    65,    47,    47,
      49,    49,    50,    50,    51,    51,    67,   144,   145,    44,
      44,    60,    56,    61,    62,    63,    64,    65,    78,    79,
      80,    66,    93,    86,    81,    88,    67,    61,    62,    63,
      64,    65,   109,    91,   121,    66,   134,   135,   136,   137,
      67,   152,    34,    54,   140,    82,   141,    84,   115,   117,
      89,   119,   118
};

static const yytype_uint8 yycheck[] =
{
      19,    31,    60,    31,    21,    31,     0,    31,    37,    28,
       2,    55,    31,    38,    58,    21,    46,    21,    46,    37,
      46,    28,    46,    67,    21,    42,     8,    46,    10,    11,
      12,    13,    38,    25,    78,    93,    80,    40,    42,    38,
      32,    38,    86,    21,    39,     8,    28,    10,    11,    12,
      13,    22,   137,    24,    25,    26,    27,    28,    40,    21,
      38,    32,    21,   148,   149,    28,    37,    14,   153,   113,
      28,    42,    16,    17,    18,    19,    38,    40,    15,    38,
      37,    28,    33,    34,    35,    29,    30,    31,    32,    31,
      32,    39,   136,     3,     4,     5,     6,   141,     3,     4,
       5,     6,     7,    24,    25,    26,    27,    28,   138,   139,
     138,   139,   138,   139,   138,   139,    37,   138,   139,   138,
     139,    22,    42,    24,    25,    26,    27,    28,    37,    37,
      15,    32,    20,    37,    41,    37,    37,    24,    25,    26,
      27,    28,    28,    21,    38,    32,    42,    42,    37,     9,
      37,     9,    29,    32,    38,    46,    39,    57,    91,   102,
      66,   107,   103
};

/* YYSTOS[STATE-NUM] -- The (internal number of the) accessing
   symbol of state STATE-NUM.  */
static const yytype_uint8 yystos[] =
{
       0,    44,    48,     0,     3,     4,     5,     6,     7,    45,
      46,    49,    51,    14,    28,    37,    50,    38,    37,    47,
       3,    51,    52,    53,    54,    40,    55,    28,    38,    39,
      51,    56,    57,    55,    54,    28,    58,    59,     8,    10,
      11,    12,    13,    28,    55,    60,    61,    62,    63,    69,
      72,    73,    74,    75,    56,    15,    42,    39,    37,    70,
      22,    24,    25,    26,    27,    28,    32,    37,    42,    76,
      77,    78,    79,    81,    83,    85,    86,    87,    37,    37,
      15,    41,    60,    76,    58,    76,    37,    78,    37,    86,
      76,    21,    42,    20,    16,    17,    18,    19,    29,    30,
      31,    32,    80,    82,    33,    34,    35,    84,    76,    28,
      76,    38,    76,    88,    38,    77,    78,    81,    83,    85,
      38,    38,    42,     8,    55,    62,    66,    69,    72,    73,
      38,    76,    89,    90,    42,    42,    37,     9,    65,    71,
      38,    39,    76,    66,    61,    61,    76,    38,    64,    67,
      66,    66,     9,    68,    66
};

#define yyerrok		(yyerrstatus = 0)
#define yyclearin	(yychar = YYEMPTY)
#define YYEMPTY		(-2)
#define YYEOF		0

#define YYACCEPT	goto yyacceptlab
#define YYABORT		goto yyabortlab
#define YYERROR		goto yyerrorlab


/* Like YYERROR except do call yyerror.  This remains here temporarily
   to ease the transition to the new meaning of YYERROR, for GCC.
   Once GCC version 2 has supplanted version 1, this can go.  */

#define YYFAIL		goto yyerrlab

#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)					\
do								\
  if (yychar == YYEMPTY && yylen == 1)				\
    {								\
      yychar = (Token);						\
      yylval = (Value);						\
      yytoken = YYTRANSLATE (yychar);				\
      YYPOPSTACK (1);						\
      goto yybackup;						\
    }								\
  else								\
    {								\
      yyerror (YY_("syntax error: cannot back up")); \
      YYERROR;							\
    }								\
while (YYID (0))


#define YYTERROR	1
#define YYERRCODE	256


/* YYLLOC_DEFAULT -- Set CURRENT to span from RHS[1] to RHS[N].
   If N is 0, then set CURRENT to the empty location which ends
   the previous symbol: RHS[0] (always defined).  */

#define YYRHSLOC(Rhs, K) ((Rhs)[K])
#ifndef YYLLOC_DEFAULT
# define YYLLOC_DEFAULT(Current, Rhs, N)				\
    do									\
      if (YYID (N))                                                    \
	{								\
	  (Current).first_line   = YYRHSLOC (Rhs, 1).first_line;	\
	  (Current).first_column = YYRHSLOC (Rhs, 1).first_column;	\
	  (Current).last_line    = YYRHSLOC (Rhs, N).last_line;		\
	  (Current).last_column  = YYRHSLOC (Rhs, N).last_column;	\
	}								\
      else								\
	{								\
	  (Current).first_line   = (Current).last_line   =		\
	    YYRHSLOC (Rhs, 0).last_line;				\
	  (Current).first_column = (Current).last_column =		\
	    YYRHSLOC (Rhs, 0).last_column;				\
	}								\
    while (YYID (0))
#endif


/* YY_LOCATION_PRINT -- Print the location on the stream.
   This macro was not mandated originally: define only if we know
   we won't break user code: when these are the locations we know.  */

#ifndef YY_LOCATION_PRINT
# if YYLTYPE_IS_TRIVIAL
#  define YY_LOCATION_PRINT(File, Loc)			\
     fprintf (File, "%d.%d-%d.%d",			\
	      (Loc).first_line, (Loc).first_column,	\
	      (Loc).last_line,  (Loc).last_column)
# else
#  define YY_LOCATION_PRINT(File, Loc) ((void) 0)
# endif
#endif


/* YYLEX -- calling `yylex' with the right arguments.  */

#ifdef YYLEX_PARAM
# define YYLEX yylex (YYLEX_PARAM)
#else
# define YYLEX yylex ()
#endif

/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)			\
do {						\
  if (yydebug)					\
    YYFPRINTF Args;				\
} while (YYID (0))

# define YY_SYMBOL_PRINT(Title, Type, Value, Location)			  \
do {									  \
  if (yydebug)								  \
    {									  \
      YYFPRINTF (stderr, "%s ", Title);					  \
      yy_symbol_print (stderr,						  \
		  Type, Value); \
      YYFPRINTF (stderr, "\n");						  \
    }									  \
} while (YYID (0))


/*--------------------------------.
| Print this symbol on YYOUTPUT.  |
`--------------------------------*/

/*ARGSUSED*/
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_symbol_value_print (FILE *yyoutput, int yytype, YYSTYPE const * const yyvaluep)
#else
static void
yy_symbol_value_print (yyoutput, yytype, yyvaluep)
    FILE *yyoutput;
    int yytype;
    YYSTYPE const * const yyvaluep;
#endif
{
  if (!yyvaluep)
    return;
# ifdef YYPRINT
  if (yytype < YYNTOKENS)
    YYPRINT (yyoutput, yytoknum[yytype], *yyvaluep);
# else
  YYUSE (yyoutput);
# endif
  switch (yytype)
    {
      default:
	break;
    }
}


/*--------------------------------.
| Print this symbol on YYOUTPUT.  |
`--------------------------------*/

#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_symbol_print (FILE *yyoutput, int yytype, YYSTYPE const * const yyvaluep)
#else
static void
yy_symbol_print (yyoutput, yytype, yyvaluep)
    FILE *yyoutput;
    int yytype;
    YYSTYPE const * const yyvaluep;
#endif
{
  if (yytype < YYNTOKENS)
    YYFPRINTF (yyoutput, "token %s (", yytname[yytype]);
  else
    YYFPRINTF (yyoutput, "nterm %s (", yytname[yytype]);

  yy_symbol_value_print (yyoutput, yytype, yyvaluep);
  YYFPRINTF (yyoutput, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_stack_print (yytype_int16 *yybottom, yytype_int16 *yytop)
#else
static void
yy_stack_print (yybottom, yytop)
    yytype_int16 *yybottom;
    yytype_int16 *yytop;
#endif
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)				\
do {								\
  if (yydebug)							\
    yy_stack_print ((Bottom), (Top));				\
} while (YYID (0))


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_reduce_print (YYSTYPE *yyvsp, int yyrule)
#else
static void
yy_reduce_print (yyvsp, yyrule)
    YYSTYPE *yyvsp;
    int yyrule;
#endif
{
  int yynrhs = yyr2[yyrule];
  int yyi;
  unsigned long int yylno = yyrline[yyrule];
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %lu):\n",
	     yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr, yyrhs[yyprhs[yyrule] + yyi],
		       &(yyvsp[(yyi + 1) - (yynrhs)])
		       		       );
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)		\
do {					\
  if (yydebug)				\
    yy_reduce_print (yyvsp, Rule); \
} while (YYID (0))

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args)
# define YY_SYMBOL_PRINT(Title, Type, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef	YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   YYSTACK_ALLOC_MAXIMUM < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif



#if YYERROR_VERBOSE

# ifndef yystrlen
#  if defined __GLIBC__ && defined _STRING_H
#   define yystrlen strlen
#  else
/* Return the length of YYSTR.  */
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static YYSIZE_T
yystrlen (const char *yystr)
#else
static YYSIZE_T
yystrlen (yystr)
    const char *yystr;
#endif
{
  YYSIZE_T yylen;
  for (yylen = 0; yystr[yylen]; yylen++)
    continue;
  return yylen;
}
#  endif
# endif

# ifndef yystpcpy
#  if defined __GLIBC__ && defined _STRING_H && defined _GNU_SOURCE
#   define yystpcpy stpcpy
#  else
/* Copy YYSRC to YYDEST, returning the address of the terminating '\0' in
   YYDEST.  */
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static char *
yystpcpy (char *yydest, const char *yysrc)
#else
static char *
yystpcpy (yydest, yysrc)
    char *yydest;
    const char *yysrc;
#endif
{
  char *yyd = yydest;
  const char *yys = yysrc;

  while ((*yyd++ = *yys++) != '\0')
    continue;

  return yyd - 1;
}
#  endif
# endif

# ifndef yytnamerr
/* Copy to YYRES the contents of YYSTR after stripping away unnecessary
   quotes and backslashes, so that it's suitable for yyerror.  The
   heuristic is that double-quoting is unnecessary unless the string
   contains an apostrophe, a comma, or backslash (other than
   backslash-backslash).  YYSTR is taken from yytname.  If YYRES is
   null, do not copy; instead, return the length of what the result
   would have been.  */
static YYSIZE_T
yytnamerr (char *yyres, const char *yystr)
{
  if (*yystr == '"')
    {
      YYSIZE_T yyn = 0;
      char const *yyp = yystr;

      for (;;)
	switch (*++yyp)
	  {
	  case '\'':
	  case ',':
	    goto do_not_strip_quotes;

	  case '\\':
	    if (*++yyp != '\\')
	      goto do_not_strip_quotes;
	    /* Fall through.  */
	  default:
	    if (yyres)
	      yyres[yyn] = *yyp;
	    yyn++;
	    break;

	  case '"':
	    if (yyres)
	      yyres[yyn] = '\0';
	    return yyn;
	  }
    do_not_strip_quotes: ;
    }

  if (! yyres)
    return yystrlen (yystr);

  return yystpcpy (yyres, yystr) - yyres;
}
# endif

/* Copy into YYRESULT an error message about the unexpected token
   YYCHAR while in state YYSTATE.  Return the number of bytes copied,
   including the terminating null byte.  If YYRESULT is null, do not
   copy anything; just return the number of bytes that would be
   copied.  As a special case, return 0 if an ordinary "syntax error"
   message will do.  Return YYSIZE_MAXIMUM if overflow occurs during
   size calculation.  */
static YYSIZE_T
yysyntax_error (char *yyresult, int yystate, int yychar)
{
  int yyn = yypact[yystate];

  if (! (YYPACT_NINF < yyn && yyn <= YYLAST))
    return 0;
  else
    {
      int yytype = YYTRANSLATE (yychar);
      YYSIZE_T yysize0 = yytnamerr (0, yytname[yytype]);
      YYSIZE_T yysize = yysize0;
      YYSIZE_T yysize1;
      int yysize_overflow = 0;
      enum { YYERROR_VERBOSE_ARGS_MAXIMUM = 5 };
      char const *yyarg[YYERROR_VERBOSE_ARGS_MAXIMUM];
      int yyx;

# if 0
      /* This is so xgettext sees the translatable formats that are
	 constructed on the fly.  */
      YY_("syntax error, unexpected %s");
      YY_("syntax error, unexpected %s, expecting %s");
      YY_("syntax error, unexpected %s, expecting %s or %s");
      YY_("syntax error, unexpected %s, expecting %s or %s or %s");
      YY_("syntax error, unexpected %s, expecting %s or %s or %s or %s");
# endif
      char *yyfmt;
      char const *yyf;
      static char const yyunexpected[] = "syntax error, unexpected %s";
      static char const yyexpecting[] = ", expecting %s";
      static char const yyor[] = " or %s";
      char yyformat[sizeof yyunexpected
		    + sizeof yyexpecting - 1
		    + ((YYERROR_VERBOSE_ARGS_MAXIMUM - 2)
		       * (sizeof yyor - 1))];
      char const *yyprefix = yyexpecting;

      /* Start YYX at -YYN if negative to avoid negative indexes in
	 YYCHECK.  */
      int yyxbegin = yyn < 0 ? -yyn : 0;

      /* Stay within bounds of both yycheck and yytname.  */
      int yychecklim = YYLAST - yyn + 1;
      int yyxend = yychecklim < YYNTOKENS ? yychecklim : YYNTOKENS;
      int yycount = 1;

      yyarg[0] = yytname[yytype];
      yyfmt = yystpcpy (yyformat, yyunexpected);

      for (yyx = yyxbegin; yyx < yyxend; ++yyx)
	if (yycheck[yyx + yyn] == yyx && yyx != YYTERROR)
	  {
	    if (yycount == YYERROR_VERBOSE_ARGS_MAXIMUM)
	      {
		yycount = 1;
		yysize = yysize0;
		yyformat[sizeof yyunexpected - 1] = '\0';
		break;
	      }
	    yyarg[yycount++] = yytname[yyx];
	    yysize1 = yysize + yytnamerr (0, yytname[yyx]);
	    yysize_overflow |= (yysize1 < yysize);
	    yysize = yysize1;
	    yyfmt = yystpcpy (yyfmt, yyprefix);
	    yyprefix = yyor;
	  }

      yyf = YY_(yyformat);
      yysize1 = yysize + yystrlen (yyf);
      yysize_overflow |= (yysize1 < yysize);
      yysize = yysize1;

      if (yysize_overflow)
	return YYSIZE_MAXIMUM;

      if (yyresult)
	{
	  /* Avoid sprintf, as that infringes on the user's name space.
	     Don't have undefined behavior even if the translation
	     produced a string with the wrong number of "%s"s.  */
	  char *yyp = yyresult;
	  int yyi = 0;
	  while ((*yyp = *yyf) != '\0')
	    {
	      if (*yyp == '%' && yyf[1] == 's' && yyi < yycount)
		{
		  yyp += yytnamerr (yyp, yyarg[yyi++]);
		  yyf += 2;
		}
	      else
		{
		  yyp++;
		  yyf++;
		}
	    }
	}
      return yysize;
    }
}
#endif /* YYERROR_VERBOSE */


/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

/*ARGSUSED*/
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yydestruct (const char *yymsg, int yytype, YYSTYPE *yyvaluep)
#else
static void
yydestruct (yymsg, yytype, yyvaluep)
    const char *yymsg;
    int yytype;
    YYSTYPE *yyvaluep;
#endif
{
  YYUSE (yyvaluep);

  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yytype, yyvaluep, yylocationp);

  switch (yytype)
    {

      default:
	break;
    }
}

/* Prevent warnings from -Wmissing-prototypes.  */
#ifdef YYPARSE_PARAM
#if defined __STDC__ || defined __cplusplus
int yyparse (void *YYPARSE_PARAM);
#else
int yyparse ();
#endif
#else /* ! YYPARSE_PARAM */
#if defined __STDC__ || defined __cplusplus
int yyparse (void);
#else
int yyparse ();
#endif
#endif /* ! YYPARSE_PARAM */


/* The lookahead symbol.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;

/* Number of syntax errors so far.  */
int yynerrs;



/*-------------------------.
| yyparse or yypush_parse.  |
`-------------------------*/

#ifdef YYPARSE_PARAM
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
int
yyparse (void *YYPARSE_PARAM)
#else
int
yyparse (YYPARSE_PARAM)
    void *YYPARSE_PARAM;
#endif
#else /* ! YYPARSE_PARAM */
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
int
yyparse (void)
#else
int
yyparse ()

#endif
#endif
{


    int yystate;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus;

    /* The stacks and their tools:
       `yyss': related to states.
       `yyvs': related to semantic values.

       Refer to the stacks thru separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* The state stack.  */
    yytype_int16 yyssa[YYINITDEPTH];
    yytype_int16 *yyss;
    yytype_int16 *yyssp;

    /* The semantic value stack.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs;
    YYSTYPE *yyvsp;

    YYSIZE_T yystacksize;

  int yyn;
  int yyresult;
  /* Lookahead token as an internal (translated) token number.  */
  int yytoken;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;

#if YYERROR_VERBOSE
  /* Buffer for error messages, and its allocated size.  */
  char yymsgbuf[128];
  char *yymsg = yymsgbuf;
  YYSIZE_T yymsg_alloc = sizeof yymsgbuf;
#endif

#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  yytoken = 0;
  yyss = yyssa;
  yyvs = yyvsa;
  yystacksize = YYINITDEPTH;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yystate = 0;
  yyerrstatus = 0;
  yynerrs = 0;
  yychar = YYEMPTY; /* Cause a token to be read.  */

  /* Initialize stack pointers.
     Waste one element of value and location stack
     so that they stay on the same level as the state stack.
     The wasted elements are never initialized.  */
  yyssp = yyss;
  yyvsp = yyvs;

  goto yysetstate;

/*------------------------------------------------------------.
| yynewstate -- Push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
 yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;

 yysetstate:
  *yyssp = yystate;

  if (yyss + yystacksize - 1 <= yyssp)
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYSIZE_T yysize = yyssp - yyss + 1;

#ifdef yyoverflow
      {
	/* Give user a chance to reallocate the stack.  Use copies of
	   these so that the &'s don't force the real ones into
	   memory.  */
	YYSTYPE *yyvs1 = yyvs;
	yytype_int16 *yyss1 = yyss;

	/* Each stack pointer address is followed by the size of the
	   data in use in that stack, in bytes.  This used to be a
	   conditional around just the two extra args, but that might
	   be undefined if yyoverflow is a macro.  */
	yyoverflow (YY_("memory exhausted"),
		    &yyss1, yysize * sizeof (*yyssp),
		    &yyvs1, yysize * sizeof (*yyvsp),
		    &yystacksize);

	yyss = yyss1;
	yyvs = yyvs1;
      }
#else /* no yyoverflow */
# ifndef YYSTACK_RELOCATE
      goto yyexhaustedlab;
# else
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
	goto yyexhaustedlab;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
	yystacksize = YYMAXDEPTH;

      {
	yytype_int16 *yyss1 = yyss;
	union yyalloc *yyptr =
	  (union yyalloc *) YYSTACK_ALLOC (YYSTACK_BYTES (yystacksize));
	if (! yyptr)
	  goto yyexhaustedlab;
	YYSTACK_RELOCATE (yyss_alloc, yyss);
	YYSTACK_RELOCATE (yyvs_alloc, yyvs);
#  undef YYSTACK_RELOCATE
	if (yyss1 != yyssa)
	  YYSTACK_FREE (yyss1);
      }
# endif
#endif /* no yyoverflow */

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;

      YYDPRINTF ((stderr, "Stack size increased to %lu\n",
		  (unsigned long int) yystacksize));

      if (yyss + yystacksize - 1 <= yyssp)
	YYABORT;
    }

  YYDPRINTF ((stderr, "Entering state %d\n", yystate));

  if (yystate == YYFINAL)
    YYACCEPT;

  goto yybackup;

/*-----------.
| yybackup.  |
`-----------*/
yybackup:

  /* Do appropriate processing given the current state.  Read a
     lookahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to lookahead token.  */
  yyn = yypact[yystate];
  if (yyn == YYPACT_NINF)
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either YYEMPTY or YYEOF or a valid lookahead symbol.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token: "));
      yychar = YYLEX;
    }

  if (yychar <= YYEOF)
    {
      yychar = yytoken = YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YY_SYMBOL_PRINT ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    goto yydefault;
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yyn == 0 || yyn == YYTABLE_NINF)
	goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the lookahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);

  /* Discard the shifted token.  */
  yychar = YYEMPTY;

  yystate = yyn;
  *++yyvsp = yylval;

  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- Do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     `$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
        case 2:

/* Line 1455 of yacc.c  */
#line 122 "fast_lang.y"
    {
    if (!hasMainFunction) {
        yyerror("Error: No main function defined");
    }
;}
    break;

  case 3:

/* Line 1455 of yacc.c  */
#line 129 "fast_lang.y"
    { (yyval.type) = strdup("int"); ;}
    break;

  case 4:

/* Line 1455 of yacc.c  */
#line 130 "fast_lang.y"
    { (yyval.type) = strdup("void"); ;}
    break;

  case 5:

/* Line 1455 of yacc.c  */
#line 133 "fast_lang.y"
    {
    hasMainFunction = true;
    currentFunctionType = (yyvsp[(1) - (4)].type); // Will be "int" or "void"
    if (!addSymbol("main", (yyvsp[(1) - (4)].type), true)) {
        yyerror("Error: Function main already defined");
    }
    threeAddressCode.push_back("func_begin main");
;}
    break;

  case 6:

/* Line 1455 of yacc.c  */
#line 140 "fast_lang.y"
    {
    threeAddressCode.push_back("func_end main");
;}
    break;

  case 9:

/* Line 1455 of yacc.c  */
#line 149 "fast_lang.y"
    {
    currentFunctionType = (yyvsp[(1) - (2)].type);
    if (!addSymbol((yyvsp[(2) - (2)].id), (yyvsp[(1) - (2)].type), true)) {
        std::string error = "Error: Function " + std::string((yyvsp[(2) - (2)].id)) + " already defined";
        yyerror(error.c_str());
    }
    threeAddressCode.push_back("func_begin " + std::string((yyvsp[(2) - (2)].id)));
;}
    break;

  case 10:

/* Line 1455 of yacc.c  */
#line 156 "fast_lang.y"
    {
    threeAddressCode.push_back("func_end " + std::string((yyvsp[(2) - (7)].id)));
    free((yyvsp[(2) - (7)].id));
;}
    break;

  case 11:

/* Line 1455 of yacc.c  */
#line 162 "fast_lang.y"
    { (yyval.type) = strdup("void"); ;}
    break;

  case 12:

/* Line 1455 of yacc.c  */
#line 163 "fast_lang.y"
    { (yyval.type) = (yyvsp[(1) - (1)].type); ;}
    break;

  case 13:

/* Line 1455 of yacc.c  */
#line 166 "fast_lang.y"
    { (yyval.type) = strdup("int"); ;}
    break;

  case 14:

/* Line 1455 of yacc.c  */
#line 167 "fast_lang.y"
    { (yyval.type) = strdup("bool"); ;}
    break;

  case 15:

/* Line 1455 of yacc.c  */
#line 168 "fast_lang.y"
    { (yyval.type) = strdup("string"); ;}
    break;

  case 16:

/* Line 1455 of yacc.c  */
#line 169 "fast_lang.y"
    { (yyval.type) = strdup("char"); ;}
    break;

  case 21:

/* Line 1455 of yacc.c  */
#line 180 "fast_lang.y"
    {
    if (!addSymbol((yyvsp[(2) - (2)].id), (yyvsp[(1) - (2)].type))) {
        std::string error = "Error: Parameter " + std::string((yyvsp[(2) - (2)].id)) + " already defined";
        yyerror(error.c_str());
    }
    free((yyvsp[(2) - (2)].id));
;}
    break;

  case 25:

/* Line 1455 of yacc.c  */
#line 197 "fast_lang.y"
    {
    currentDeclType = (yyvsp[(1) - (3)].type);
    free((yyvsp[(1) - (3)].type));
;}
    break;

  case 26:

/* Line 1455 of yacc.c  */
#line 203 "fast_lang.y"
    {
    // nothing to do
;}
    break;

  case 27:

/* Line 1455 of yacc.c  */
#line 206 "fast_lang.y"
    {
    // nothing to do
;}
    break;

  case 28:

/* Line 1455 of yacc.c  */
#line 211 "fast_lang.y"
    {
    if (!addSymbol((yyvsp[(1) - (1)].id), currentDeclType)) {
        std::string error = "Error: Variable " + std::string((yyvsp[(1) - (1)].id)) + " already defined";
        yyerror(error.c_str());
    }
    free((yyvsp[(1) - (1)].id));
;}
    break;

  case 29:

/* Line 1455 of yacc.c  */
#line 218 "fast_lang.y"
    {
    // type checking here (optional): make sure $3 type matches currentDeclType
    if (!addSymbol((yyvsp[(1) - (3)].id), currentDeclType)) {
        std::string error = "Error: Variable " + std::string((yyvsp[(1) - (3)].id)) + " already defined";
        yyerror(error.c_str());
    }
    threeAddressCode.push_back(std::string((yyvsp[(1) - (3)].id)) + " := " + std::string((yyvsp[(3) - (3)].expr_val)));
    free((yyvsp[(1) - (3)].id));
;}
    break;

  case 38:

/* Line 1455 of yacc.c  */
#line 241 "fast_lang.y"
    {
    auto symbol = findSymbol((yyvsp[(1) - (4)].id));
    if (!symbol) {
        std::string error = "Error: Variable " + std::string((yyvsp[(1) - (4)].id)) + " used before declaration";
        yyerror(error.c_str());
    }
    threeAddressCode.push_back(std::string((yyvsp[(1) - (4)].id)) + " := " + std::string((yyvsp[(3) - (4)].expr_val)));
    free((yyvsp[(1) - (4)].id));
;}
    break;

  case 39:

/* Line 1455 of yacc.c  */
#line 252 "fast_lang.y"
    { 
    std::string elseLabel = newLabel();
    std::string endLabel = newLabel();
    threeAddressCode.push_back("if " + std::string((yyvsp[(3) - (7)].expr_val)) + " == 0 goto " + elseLabel);
    threeAddressCode.push_back("goto " + endLabel);
    threeAddressCode.push_back(elseLabel + ":");
    loopLabelsStack.push_back({elseLabel, endLabel});
;}
    break;

  case 40:

/* Line 1455 of yacc.c  */
#line 259 "fast_lang.y"
    {
    threeAddressCode.push_back(loopLabelsStack.back().endLabel + ":");
    loopLabelsStack.pop_back();
;}
    break;

  case 41:

/* Line 1455 of yacc.c  */
#line 263 "fast_lang.y"
    {  // Handle if without else
    std::string endLabel = newLabel();
    threeAddressCode.push_back("if " + std::string((yyvsp[(3) - (5)].expr_val)) + " == 0 goto " + endLabel);
    loopLabelsStack.push_back({"", endLabel});
;}
    break;

  case 42:

/* Line 1455 of yacc.c  */
#line 267 "fast_lang.y"
    {
    threeAddressCode.push_back(loopLabelsStack.back().endLabel + ":");
    loopLabelsStack.pop_back();
;}
    break;

  case 45:

/* Line 1455 of yacc.c  */
#line 275 "fast_lang.y"
    {
                std::string elseLabel = newLabel();
                std::string endLabel = newLabel();
                threeAddressCode.push_back("if " + std::string((yyvsp[(3) - (4)].expr_val)) + " == 0 goto " + elseLabel);
                loopLabelsStack.push_back({elseLabel, endLabel});
            ;}
    break;

  case 46:

/* Line 1455 of yacc.c  */
#line 280 "fast_lang.y"
    {
                threeAddressCode.push_back("goto " + loopLabelsStack.back().endLabel);
                threeAddressCode.push_back(loopLabelsStack.back().startLabel + ":");
            ;}
    break;

  case 47:

/* Line 1455 of yacc.c  */
#line 283 "fast_lang.y"
    {
                threeAddressCode.push_back(loopLabelsStack.back().endLabel + ":");
                loopLabelsStack.pop_back();
            ;}
    break;

  case 52:

/* Line 1455 of yacc.c  */
#line 293 "fast_lang.y"
    {
    std::string startLabel = newLabel();
    threeAddressCode.push_back(startLabel + ":");
    loopLabelsStack.push_back({startLabel, ""});
;}
    break;

  case 53:

/* Line 1455 of yacc.c  */
#line 297 "fast_lang.y"
    {
    std::string endLabel = newLabel();
    threeAddressCode.push_back("if " + std::string((yyvsp[(4) - (5)].expr_val)) + " == 0 goto " + endLabel);
    loopLabelsStack.back().endLabel = endLabel;
;}
    break;

  case 54:

/* Line 1455 of yacc.c  */
#line 301 "fast_lang.y"
    {
    threeAddressCode.push_back("goto " + loopLabelsStack.back().startLabel);
    threeAddressCode.push_back(loopLabelsStack.back().endLabel + ":");
    loopLabelsStack.pop_back();
;}
    break;

  case 56:

/* Line 1455 of yacc.c  */
#line 309 "fast_lang.y"
    {
    threeAddressCode.push_back("return " + std::string((yyvsp[(2) - (3)].expr_val)));
;}
    break;

  case 57:

/* Line 1455 of yacc.c  */
#line 312 "fast_lang.y"
    {
    if (currentFunctionType != "void") {
        yyerror("Error: Non-void function must return a value");
    }
    threeAddressCode.push_back("return");
;}
    break;

  case 60:

/* Line 1455 of yacc.c  */
#line 322 "fast_lang.y"
    {
    threeAddressCode.push_back("param " + std::string((yyvsp[(3) - (5)].expr_val)));
    threeAddressCode.push_back("call print, 1");
;}
    break;

  case 61:

/* Line 1455 of yacc.c  */
#line 328 "fast_lang.y"
    {
    auto symbol = findSymbol((yyvsp[(3) - (5)].id));
    if (!symbol) {
        std::string error = "Error: Variable " + std::string((yyvsp[(3) - (5)].id)) + " used before declaration";
        yyerror(error.c_str());
    }
    threeAddressCode.push_back("param " + std::string((yyvsp[(3) - (5)].id)));
    threeAddressCode.push_back("call scan, 1");
    free((yyvsp[(3) - (5)].id));
;}
    break;

  case 62:

/* Line 1455 of yacc.c  */
#line 340 "fast_lang.y"
    {
    std::string temp = newTemp();
    threeAddressCode.push_back(temp + " := " + std::string((yyvsp[(1) - (3)].expr_val)) + " or " + std::string((yyvsp[(3) - (3)].expr_val)));
    (yyval.expr_val) = strdup(temp.c_str());
;}
    break;

  case 63:

/* Line 1455 of yacc.c  */
#line 345 "fast_lang.y"
    { (yyval.expr_val) = (yyvsp[(1) - (1)].expr_val); ;}
    break;

  case 64:

/* Line 1455 of yacc.c  */
#line 348 "fast_lang.y"
    {
    std::string temp = newTemp();
    threeAddressCode.push_back(temp + " := " + std::string((yyvsp[(1) - (3)].expr_val)) + " and " + std::string((yyvsp[(3) - (3)].expr_val)));
    (yyval.expr_val) = strdup(temp.c_str());
;}
    break;

  case 65:

/* Line 1455 of yacc.c  */
#line 353 "fast_lang.y"
    { (yyval.expr_val) = (yyvsp[(1) - (1)].expr_val); ;}
    break;

  case 66:

/* Line 1455 of yacc.c  */
#line 356 "fast_lang.y"
    {
    std::string temp = newTemp();
    threeAddressCode.push_back(temp + " := not " + std::string((yyvsp[(2) - (2)].expr_val)));
    (yyval.expr_val) = strdup(temp.c_str());
;}
    break;

  case 67:

/* Line 1455 of yacc.c  */
#line 361 "fast_lang.y"
    { (yyval.expr_val) = (yyvsp[(1) - (1)].expr_val); ;}
    break;

  case 68:

/* Line 1455 of yacc.c  */
#line 364 "fast_lang.y"
    {
    std::string temp = newTemp();
    std::string op;
    switch((yyvsp[(2) - (3)].op_val)) {
        case '<': op = "<"; break;
        case '>': op = ">"; break;
        case LE: op = "<="; break;
        case GE: op = ">="; break;
        case EQ: op = "=="; break;
        case NE: op = "!="; break;
        default: op = "==";
    }
    threeAddressCode.push_back(temp + " := " + std::string((yyvsp[(1) - (3)].expr_val)) + " " + op + " " + std::string((yyvsp[(3) - (3)].expr_val)));
    (yyval.expr_val) = strdup(temp.c_str());
;}
    break;

  case 69:

/* Line 1455 of yacc.c  */
#line 379 "fast_lang.y"
    { (yyval.expr_val) = (yyvsp[(1) - (1)].expr_val); ;}
    break;

  case 70:

/* Line 1455 of yacc.c  */
#line 382 "fast_lang.y"
    { (yyval.op_val) = '<'; ;}
    break;

  case 71:

/* Line 1455 of yacc.c  */
#line 383 "fast_lang.y"
    { (yyval.op_val) = '>'; ;}
    break;

  case 72:

/* Line 1455 of yacc.c  */
#line 384 "fast_lang.y"
    { (yyval.op_val) = LE; ;}
    break;

  case 73:

/* Line 1455 of yacc.c  */
#line 385 "fast_lang.y"
    { (yyval.op_val) = GE; ;}
    break;

  case 74:

/* Line 1455 of yacc.c  */
#line 386 "fast_lang.y"
    { (yyval.op_val) = EQ; ;}
    break;

  case 75:

/* Line 1455 of yacc.c  */
#line 387 "fast_lang.y"
    { (yyval.op_val) = NE; ;}
    break;

  case 76:

/* Line 1455 of yacc.c  */
#line 390 "fast_lang.y"
    {
    std::string temp = newTemp();
    threeAddressCode.push_back(temp + " := " + std::string((yyvsp[(1) - (3)].expr_val)) + " " + (char)(yyvsp[(2) - (3)].op_val) + " " + std::string((yyvsp[(3) - (3)].expr_val)));
    (yyval.expr_val) = strdup(temp.c_str());
;}
    break;

  case 77:

/* Line 1455 of yacc.c  */
#line 395 "fast_lang.y"
    { (yyval.expr_val) = (yyvsp[(1) - (1)].expr_val); ;}
    break;

  case 78:

/* Line 1455 of yacc.c  */
#line 398 "fast_lang.y"
    { (yyval.op_val) = '+'; ;}
    break;

  case 79:

/* Line 1455 of yacc.c  */
#line 399 "fast_lang.y"
    { (yyval.op_val) = '-'; ;}
    break;

  case 80:

/* Line 1455 of yacc.c  */
#line 402 "fast_lang.y"
    {
    std::string temp = newTemp();
    threeAddressCode.push_back(temp + " := " + std::string((yyvsp[(1) - (3)].expr_val)) + " " + (char)(yyvsp[(2) - (3)].op_val) + " " + std::string((yyvsp[(3) - (3)].expr_val)));
    (yyval.expr_val) = strdup(temp.c_str());
;}
    break;

  case 81:

/* Line 1455 of yacc.c  */
#line 407 "fast_lang.y"
    { (yyval.expr_val) = (yyvsp[(1) - (1)].expr_val); ;}
    break;

  case 82:

/* Line 1455 of yacc.c  */
#line 410 "fast_lang.y"
    { (yyval.op_val) = '*'; ;}
    break;

  case 83:

/* Line 1455 of yacc.c  */
#line 411 "fast_lang.y"
    { (yyval.op_val) = '/'; ;}
    break;

  case 84:

/* Line 1455 of yacc.c  */
#line 412 "fast_lang.y"
    { (yyval.op_val) = '%'; ;}
    break;

  case 85:

/* Line 1455 of yacc.c  */
#line 415 "fast_lang.y"
    {
    std::string temp = newTemp();
    threeAddressCode.push_back(temp + " := -" + std::string((yyvsp[(2) - (2)].expr_val)));
    (yyval.expr_val) = strdup(temp.c_str());
;}
    break;

  case 86:

/* Line 1455 of yacc.c  */
#line 420 "fast_lang.y"
    { (yyval.expr_val) = (yyvsp[(1) - (1)].expr_val); ;}
    break;

  case 87:

/* Line 1455 of yacc.c  */
#line 423 "fast_lang.y"
    {
    std::string temp = newTemp();
    threeAddressCode.push_back(temp + " := " + std::to_string((yyvsp[(1) - (1)].int_val)));
    (yyval.expr_val) = strdup(temp.c_str());
;}
    break;

  case 88:

/* Line 1455 of yacc.c  */
#line 428 "fast_lang.y"
    {
    std::string temp = newTemp();
    threeAddressCode.push_back(temp + " := " + ((yyvsp[(1) - (1)].bool_val) ? "true" : "false"));
    (yyval.expr_val) = strdup(temp.c_str());
;}
    break;

  case 89:

/* Line 1455 of yacc.c  */
#line 433 "fast_lang.y"
    {
    std::string temp = newTemp();
    threeAddressCode.push_back(temp + " := \"" + std::string((yyvsp[(1) - (1)].str_val)) + "\"");
    (yyval.expr_val) = strdup(temp.c_str());
    free((yyvsp[(1) - (1)].str_val));
;}
    break;

  case 90:

/* Line 1455 of yacc.c  */
#line 439 "fast_lang.y"
    {
    std::string temp = newTemp();
    threeAddressCode.push_back(temp + " := '" + std::string(1, (yyvsp[(1) - (1)].char_val)) + "'");
    (yyval.expr_val) = strdup(temp.c_str());
;}
    break;

  case 91:

/* Line 1455 of yacc.c  */
#line 444 "fast_lang.y"
    { (yyval.expr_val) = (yyvsp[(1) - (1)].expr_val); ;}
    break;

  case 92:

/* Line 1455 of yacc.c  */
#line 445 "fast_lang.y"
    {
    auto symbol = findSymbol((yyvsp[(1) - (1)].id));
    if (!symbol) {
        std::string error = "Error: Variable " + std::string((yyvsp[(1) - (1)].id)) + " used before declaration";
        yyerror(error.c_str());
    }
    (yyval.expr_val) = strdup((yyvsp[(1) - (1)].id));
    free((yyvsp[(1) - (1)].id));
;}
    break;

  case 93:

/* Line 1455 of yacc.c  */
#line 454 "fast_lang.y"
    { (yyval.expr_val) = (yyvsp[(2) - (3)].expr_val); ;}
    break;

  case 94:

/* Line 1455 of yacc.c  */
#line 457 "fast_lang.y"
    { parameterCount = 0; ;}
    break;

  case 95:

/* Line 1455 of yacc.c  */
#line 457 "fast_lang.y"
    {
    auto symbol = findSymbol((yyvsp[(1) - (5)].id));
    if (!symbol || !symbol->isFunction) {
        yyerror("Error: Function not found or invalid");
    }
    std::string temp = newTemp();
    threeAddressCode.push_back("call " + std::string((yyvsp[(1) - (5)].id)) + ", " + std::to_string(parameterCount));
    threeAddressCode.push_back(temp + " := return_value");
    (yyval.expr_val) = strdup(temp.c_str());
    free((yyvsp[(1) - (5)].id));
;}
    break;

  case 97:

/* Line 1455 of yacc.c  */
#line 471 "fast_lang.y"
    { (yyval.expr_val) = strdup(""); ;}
    break;

  case 98:

/* Line 1455 of yacc.c  */
#line 474 "fast_lang.y"
    {
    threeAddressCode.push_back("param " + std::string((yyvsp[(3) - (3)].expr_val)));
    parameterCount++;
    (yyval.expr_val) = strdup("");
;}
    break;

  case 99:

/* Line 1455 of yacc.c  */
#line 479 "fast_lang.y"
    {
    threeAddressCode.push_back("param " + std::string((yyvsp[(1) - (1)].expr_val)));
    parameterCount = 1;
    (yyval.expr_val) = strdup("");
;}
    break;



/* Line 1455 of yacc.c  */
#line 2281 "fast_lang.tab.c"
      default: break;
    }
  YY_SYMBOL_PRINT ("-> $$ =", yyr1[yyn], &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);

  *++yyvsp = yyval;

  /* Now `shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */

  yyn = yyr1[yyn];

  yystate = yypgoto[yyn - YYNTOKENS] + *yyssp;
  if (0 <= yystate && yystate <= YYLAST && yycheck[yystate] == *yyssp)
    yystate = yytable[yystate];
  else
    yystate = yydefgoto[yyn - YYNTOKENS];

  goto yynewstate;


/*------------------------------------.
| yyerrlab -- here on detecting error |
`------------------------------------*/
yyerrlab:
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
#if ! YYERROR_VERBOSE
      yyerror (YY_("syntax error"));
#else
      {
	YYSIZE_T yysize = yysyntax_error (0, yystate, yychar);
	if (yymsg_alloc < yysize && yymsg_alloc < YYSTACK_ALLOC_MAXIMUM)
	  {
	    YYSIZE_T yyalloc = 2 * yysize;
	    if (! (yysize <= yyalloc && yyalloc <= YYSTACK_ALLOC_MAXIMUM))
	      yyalloc = YYSTACK_ALLOC_MAXIMUM;
	    if (yymsg != yymsgbuf)
	      YYSTACK_FREE (yymsg);
	    yymsg = (char *) YYSTACK_ALLOC (yyalloc);
	    if (yymsg)
	      yymsg_alloc = yyalloc;
	    else
	      {
		yymsg = yymsgbuf;
		yymsg_alloc = sizeof yymsgbuf;
	      }
	  }

	if (0 < yysize && yysize <= yymsg_alloc)
	  {
	    (void) yysyntax_error (yymsg, yystate, yychar);
	    yyerror (yymsg);
	  }
	else
	  {
	    yyerror (YY_("syntax error"));
	    if (yysize != 0)
	      goto yyexhaustedlab;
	  }
      }
#endif
    }



  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
	 error, discard it.  */

      if (yychar <= YYEOF)
	{
	  /* Return failure if at end of input.  */
	  if (yychar == YYEOF)
	    YYABORT;
	}
      else
	{
	  yydestruct ("Error: discarding",
		      yytoken, &yylval);
	  yychar = YYEMPTY;
	}
    }

  /* Else will try to reuse lookahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:

  /* Pacify compilers like GCC when the user code never invokes
     YYERROR and the label yyerrorlab therefore never appears in user
     code.  */
  if (/*CONSTCOND*/ 0)
     goto yyerrorlab;

  /* Do not reclaim the symbols of the rule which action triggered
     this YYERROR.  */
  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;	/* Each real token shifted decrements this.  */

  for (;;)
    {
      yyn = yypact[yystate];
      if (yyn != YYPACT_NINF)
	{
	  yyn += YYTERROR;
	  if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYTERROR)
	    {
	      yyn = yytable[yyn];
	      if (0 < yyn)
		break;
	    }
	}

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
	YYABORT;


      yydestruct ("Error: popping",
		  yystos[yystate], yyvsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  *++yyvsp = yylval;


  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", yystos[yyn], yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturn;

/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturn;

#if !defined(yyoverflow) || YYERROR_VERBOSE
/*-------------------------------------------------.
| yyexhaustedlab -- memory exhaustion comes here.  |
`-------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  /* Fall through.  */
#endif

yyreturn:
  if (yychar != YYEMPTY)
     yydestruct ("Cleanup: discarding lookahead",
		 yytoken, &yylval);
  /* Do not reclaim the symbols of the rule which action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
		  yystos[*yyssp], yyvsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif
#if YYERROR_VERBOSE
  if (yymsg != yymsgbuf)
    YYSTACK_FREE (yymsg);
#endif
  /* Make sure YYID is used.  */
  return YYID (yyresult);
}



/* Line 1675 of yacc.c  */
#line 486 "fast_lang.y"


void yyerror(const char* s) {
    std::cerr << "Error at line " << lineNum << ": " << s << std::endl;
}

