/* A Bison parser, made by GNU Bison 3.5.1.  */

/* Bison implementation for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2020 Free Software Foundation,
   Inc.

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

/* Undocumented macros, especially those whose name start with YY_,
   are private implementation details.  Do not rely on them.  */

/* Identify Bison output.  */
#define YYBISON 1

/* Bison version.  */
#define YYBISON_VERSION "3.5.1"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1




/* First part of user prologue.  */
#line 1 "parse.y"
     /* pars1.y    Pascal Parser      Gordon S. Novak Jr.  ; 10 Jan 24   */

/* Copyright (c) 2023 Gordon S. Novak Jr. and
   The University of Texas at Austin. */

/* 14 Feb 01; 01 Oct 04; 02 Mar 07; 27 Feb 08; 24 Jul 09; 02 Aug 12;
   30 Jul 13; 25 Jul 19 ; 28 Feb 22; 08 Jul 22; 13 Nov 23 */

/*
; This program is free software; you can redistribute it and/or modify
; it under the terms of the GNU General Public License as published by
; (at your option) any later version.

; This program is distributed in the hope that it will be useful,
; but WITHOUT ANY WARRANTY; without even the implied warranty of
; MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
; GNU General Public License for more details.

; You should have received a copy of the GNU General Public License
; along with this program; if not, see <http://www.gnu.org/licenses/>.
  */


/* NOTE:   Copy your lexan.l lexical analyzer to this directory.      */

       /* To use:
                     make pars1y              has 1 shift/reduce conflict
                     pars1y                   execute the parser
                     i:=j .
                     ^D                       control-D to end input

                     pars1y                   execute the parser
                     begin i:=j; if i+j then x:=a+b*c else x:=a*b+c; k:=i end.
                     ^D

                     pars1y                   execute the parser
                     if x+y then if y+z then i:=j else k:=2.
                     ^D

           You may copy pars1.y to be parse.y and extend it for your
           assignment.  Then use   make parser   as above.
        */

        /* Yacc reports 1 shift/reduce conflict, due to the ELSE part of
           the IF statement, but Yacc's default resolves it in the right way.*/

#include <stdio.h>
#include <assert.h>
#include <ctype.h>
#include <string.h>
#include "token.h"
#include "lexan.h"
#include "symtab.h"
#include "pprint.h"
#include "parse.h"
#include "codegen.h"

        /* define the type of the Yacc stack element to be TOKEN */

#define YYSTYPE TOKEN

TOKEN parseresult;


#line 135 "y.tab.c"

# ifndef YY_CAST
#  ifdef __cplusplus
#   define YY_CAST(Type, Val) static_cast<Type> (Val)
#   define YY_REINTERPRET_CAST(Type, Val) reinterpret_cast<Type> (Val)
#  else
#   define YY_CAST(Type, Val) ((Type) (Val))
#   define YY_REINTERPRET_CAST(Type, Val) ((Type) (Val))
#  endif
# endif
# ifndef YY_NULLPTR
#  if defined __cplusplus
#   if 201103L <= __cplusplus
#    define YY_NULLPTR nullptr
#   else
#    define YY_NULLPTR 0
#   endif
#  else
#   define YY_NULLPTR ((void*)0)
#  endif
# endif

/* Enabling verbose error messages.  */
#ifdef YYERROR_VERBOSE
# undef YYERROR_VERBOSE
# define YYERROR_VERBOSE 1
#else
# define YYERROR_VERBOSE 0
#endif


/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif
#if YYDEBUG
extern int yydebug;
#endif

/* Token type.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
  enum yytokentype
  {
    IDENTIFIER = 258,
    STRING = 259,
    NUMBER = 260,
    PLUS = 261,
    MINUS = 262,
    TIMES = 263,
    DIVIDE = 264,
    ASSIGN = 265,
    EQ = 266,
    NE = 267,
    LT = 268,
    LE = 269,
    GE = 270,
    GT = 271,
    POINT = 272,
    DOT = 273,
    AND = 274,
    OR = 275,
    NOT = 276,
    DIV = 277,
    MOD = 278,
    IN = 279,
    COMMA = 280,
    SEMICOLON = 281,
    COLON = 282,
    LPAREN = 283,
    RPAREN = 284,
    LBRACKET = 285,
    RBRACKET = 286,
    DOTDOT = 287,
    ARRAY = 288,
    BEGINBEGIN = 289,
    CASE = 290,
    CONST = 291,
    DO = 292,
    DOWNTO = 293,
    ELSE = 294,
    END = 295,
    FILEFILE = 296,
    FOR = 297,
    FUNCTION = 298,
    GOTO = 299,
    IF = 300,
    LABEL = 301,
    NIL = 302,
    OF = 303,
    PACKED = 304,
    PROCEDURE = 305,
    PROGRAM = 306,
    RECORD = 307,
    REPEAT = 308,
    SET = 309,
    THEN = 310,
    TO = 311,
    TYPE = 312,
    UNTIL = 313,
    VAR = 314,
    WHILE = 315,
    WITH = 316,
    thenthen = 317
  };
#endif
/* Tokens.  */
#define IDENTIFIER 258
#define STRING 259
#define NUMBER 260
#define PLUS 261
#define MINUS 262
#define TIMES 263
#define DIVIDE 264
#define ASSIGN 265
#define EQ 266
#define NE 267
#define LT 268
#define LE 269
#define GE 270
#define GT 271
#define POINT 272
#define DOT 273
#define AND 274
#define OR 275
#define NOT 276
#define DIV 277
#define MOD 278
#define IN 279
#define COMMA 280
#define SEMICOLON 281
#define COLON 282
#define LPAREN 283
#define RPAREN 284
#define LBRACKET 285
#define RBRACKET 286
#define DOTDOT 287
#define ARRAY 288
#define BEGINBEGIN 289
#define CASE 290
#define CONST 291
#define DO 292
#define DOWNTO 293
#define ELSE 294
#define END 295
#define FILEFILE 296
#define FOR 297
#define FUNCTION 298
#define GOTO 299
#define IF 300
#define LABEL 301
#define NIL 302
#define OF 303
#define PACKED 304
#define PROCEDURE 305
#define PROGRAM 306
#define RECORD 307
#define REPEAT 308
#define SET 309
#define THEN 310
#define TO 311
#define TYPE 312
#define UNTIL 313
#define VAR 314
#define WHILE 315
#define WITH 316
#define thenthen 317

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
typedef int YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;

int yyparse (void);





#ifdef short
# undef short
#endif

/* On compilers that do not define __PTRDIFF_MAX__ etc., make sure
   <limits.h> and (if available) <stdint.h> are included
   so that the code can choose integer types of a good width.  */

#ifndef __PTRDIFF_MAX__
# include <limits.h> /* INFRINGES ON USER NAME SPACE */
# if defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stdint.h> /* INFRINGES ON USER NAME SPACE */
#  define YY_STDINT_H
# endif
#endif

/* Narrow types that promote to a signed type and that can represent a
   signed or unsigned integer of at least N bits.  In tables they can
   save space and decrease cache pressure.  Promoting to a signed type
   helps avoid bugs in integer arithmetic.  */

#ifdef __INT_LEAST8_MAX__
typedef __INT_LEAST8_TYPE__ yytype_int8;
#elif defined YY_STDINT_H
typedef int_least8_t yytype_int8;
#else
typedef signed char yytype_int8;
#endif

#ifdef __INT_LEAST16_MAX__
typedef __INT_LEAST16_TYPE__ yytype_int16;
#elif defined YY_STDINT_H
typedef int_least16_t yytype_int16;
#else
typedef short yytype_int16;
#endif

#if defined __UINT_LEAST8_MAX__ && __UINT_LEAST8_MAX__ <= __INT_MAX__
typedef __UINT_LEAST8_TYPE__ yytype_uint8;
#elif (!defined __UINT_LEAST8_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST8_MAX <= INT_MAX)
typedef uint_least8_t yytype_uint8;
#elif !defined __UINT_LEAST8_MAX__ && UCHAR_MAX <= INT_MAX
typedef unsigned char yytype_uint8;
#else
typedef short yytype_uint8;
#endif

#if defined __UINT_LEAST16_MAX__ && __UINT_LEAST16_MAX__ <= __INT_MAX__
typedef __UINT_LEAST16_TYPE__ yytype_uint16;
#elif (!defined __UINT_LEAST16_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST16_MAX <= INT_MAX)
typedef uint_least16_t yytype_uint16;
#elif !defined __UINT_LEAST16_MAX__ && USHRT_MAX <= INT_MAX
typedef unsigned short yytype_uint16;
#else
typedef int yytype_uint16;
#endif

#ifndef YYPTRDIFF_T
# if defined __PTRDIFF_TYPE__ && defined __PTRDIFF_MAX__
#  define YYPTRDIFF_T __PTRDIFF_TYPE__
#  define YYPTRDIFF_MAXIMUM __PTRDIFF_MAX__
# elif defined PTRDIFF_MAX
#  ifndef ptrdiff_t
#   include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  endif
#  define YYPTRDIFF_T ptrdiff_t
#  define YYPTRDIFF_MAXIMUM PTRDIFF_MAX
# else
#  define YYPTRDIFF_T long
#  define YYPTRDIFF_MAXIMUM LONG_MAX
# endif
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned
# endif
#endif

#define YYSIZE_MAXIMUM                                  \
  YY_CAST (YYPTRDIFF_T,                                 \
           (YYPTRDIFF_MAXIMUM < YY_CAST (YYSIZE_T, -1)  \
            ? YYPTRDIFF_MAXIMUM                         \
            : YY_CAST (YYSIZE_T, -1)))

#define YYSIZEOF(X) YY_CAST (YYPTRDIFF_T, sizeof (X))

/* Stored state numbers (used for stacks). */
typedef yytype_uint8 yy_state_t;

/* State numbers in computations.  */
typedef int yy_state_fast_t;

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(Msgid) dgettext ("bison-runtime", Msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(Msgid) Msgid
# endif
#endif

#ifndef YY_ATTRIBUTE_PURE
# if defined __GNUC__ && 2 < __GNUC__ + (96 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_PURE __attribute__ ((__pure__))
# else
#  define YY_ATTRIBUTE_PURE
# endif
#endif

#ifndef YY_ATTRIBUTE_UNUSED
# if defined __GNUC__ && 2 < __GNUC__ + (7 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_UNUSED __attribute__ ((__unused__))
# else
#  define YY_ATTRIBUTE_UNUSED
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YYUSE(E) ((void) (E))
#else
# define YYUSE(E) /* empty */
#endif

#if defined __GNUC__ && ! defined __ICC && 407 <= __GNUC__ * 100 + __GNUC_MINOR__
/* Suppress an incorrect diagnostic about yylval being uninitialized.  */
# define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                            \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")              \
    _Pragma ("GCC diagnostic ignored \"-Wmaybe-uninitialized\"")
# define YY_IGNORE_MAYBE_UNINITIALIZED_END      \
    _Pragma ("GCC diagnostic pop")
#else
# define YY_INITIAL_VALUE(Value) Value
#endif
#ifndef YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_END
#endif
#ifndef YY_INITIAL_VALUE
# define YY_INITIAL_VALUE(Value) /* Nothing. */
#endif

#if defined __cplusplus && defined __GNUC__ && ! defined __ICC && 6 <= __GNUC__
# define YY_IGNORE_USELESS_CAST_BEGIN                          \
    _Pragma ("GCC diagnostic push")                            \
    _Pragma ("GCC diagnostic ignored \"-Wuseless-cast\"")
# define YY_IGNORE_USELESS_CAST_END            \
    _Pragma ("GCC diagnostic pop")
#endif
#ifndef YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_END
#endif


#define YY_ASSERT(E) ((void) (0 && (E)))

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
#    if ! defined _ALLOCA_H && ! defined EXIT_SUCCESS
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
      /* Use EXIT_SUCCESS as a witness for stdlib.h.  */
#     ifndef EXIT_SUCCESS
#      define EXIT_SUCCESS 0
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's 'empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (0)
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
#  if (defined __cplusplus && ! defined EXIT_SUCCESS \
       && ! ((defined YYMALLOC || defined malloc) \
             && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef EXIT_SUCCESS
#    define EXIT_SUCCESS 0
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined EXIT_SUCCESS
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined EXIT_SUCCESS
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
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

# define YYCOPY_NEEDED 1

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)                           \
    do                                                                  \
      {                                                                 \
        YYPTRDIFF_T yynewbytes;                                         \
        YYCOPY (&yyptr->Stack_alloc, Stack, yysize);                    \
        Stack = &yyptr->Stack_alloc;                                    \
        yynewbytes = yystacksize * YYSIZEOF (*Stack) + YYSTACK_GAP_MAXIMUM; \
        yyptr += yynewbytes / YYSIZEOF (*yyptr);                        \
      }                                                                 \
    while (0)

#endif

#if defined YYCOPY_NEEDED && YYCOPY_NEEDED
/* Copy COUNT objects from SRC to DST.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(Dst, Src, Count) \
      __builtin_memcpy (Dst, Src, YY_CAST (YYSIZE_T, (Count)) * sizeof (*(Src)))
#  else
#   define YYCOPY(Dst, Src, Count)              \
      do                                        \
        {                                       \
          YYPTRDIFF_T yyi;                      \
          for (yyi = 0; yyi < (Count); yyi++)   \
            (Dst)[yyi] = (Src)[yyi];            \
        }                                       \
      while (0)
#  endif
# endif
#endif /* !YYCOPY_NEEDED */

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  4
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   243

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  63
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  38
/* YYNRULES -- Number of rules.  */
#define YYNRULES  96
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  181

#define YYUNDEFTOK  2
#define YYMAXUTOK   317


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX)                                                \
  (0 <= (YYX) && (YYX) <= YYMAXUTOK ? yytranslate[YYX] : YYUNDEFTOK)

/* YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex.  */
static const yytype_int8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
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
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      45,    46,    47,    48,    49,    50,    51,    52,    53,    54,
      55,    56,    57,    58,    59,    60,    61,    62
};

#if YYDEBUG
  /* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_uint8 yyrline[] =
{
       0,    87,    87,    90,    91,    92,    94,    95,    97,    98,
      99,   100,   101,   103,   104,   106,   107,   108,   110,   111,
     113,   114,   116,   117,   119,   121,   122,   124,   125,   127,
     128,   129,   130,   132,   133,   134,   135,   136,   138,   140,
     140,   140,   140,   140,   142,   143,   145,   145,   145,   147,
     148,   149,   151,   151,   151,   151,   151,   151,   151,   153,
     154,   157,   158,   160,   161,   163,   165,   166,   168,   169,
     171,   173,   174,   176,   177,   179,   181,   182,   184,   185,
     187,   189,   190,   192,   194,   195,   196,   197,   198,   199,
     200,   202,   203,   205,   206,   208,   209
};
#endif

#if YYDEBUG || YYERROR_VERBOSE || 0
/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "$end", "error", "$undefined", "IDENTIFIER", "STRING", "NUMBER", "PLUS",
  "MINUS", "TIMES", "DIVIDE", "ASSIGN", "EQ", "NE", "LT", "LE", "GE", "GT",
  "POINT", "DOT", "AND", "OR", "NOT", "DIV", "MOD", "IN", "COMMA",
  "SEMICOLON", "COLON", "LPAREN", "RPAREN", "LBRACKET", "RBRACKET",
  "DOTDOT", "ARRAY", "BEGINBEGIN", "CASE", "CONST", "DO", "DOWNTO", "ELSE",
  "END", "FILEFILE", "FOR", "FUNCTION", "GOTO", "IF", "LABEL", "NIL", "OF",
  "PACKED", "PROCEDURE", "PROGRAM", "RECORD", "REPEAT", "SET", "THEN",
  "TO", "TYPE", "UNTIL", "VAR", "WHILE", "WITH", "thenthen", "$accept",
  "program", "unsigned_constant", "sign", "constant", "id_list",
  "simple_type", "simple_type_list", "type", "fields", "field_list",
  "expr_list", "variable", "factor", "funcall", "times_op", "term",
  "plus_op", "simple_expression", "compare_op", "expression", "numlist",
  "lblock", "cdef", "cdef_list", "cblock", "tdef", "tdef_list", "tblock",
  "vdef", "vdef_list", "vblock", "block", "endpart", "label", "statement",
  "endif", "statement_list", YY_NULLPTR
};
#endif

# ifdef YYPRINT
/* YYTOKNUM[NUM] -- (External) token number corresponding to the
   (internal) symbol number NUM (which must be that of a token).  */
static const yytype_int16 yytoknum[] =
{
       0,   256,   257,   258,   259,   260,   261,   262,   263,   264,
     265,   266,   267,   268,   269,   270,   271,   272,   273,   274,
     275,   276,   277,   278,   279,   280,   281,   282,   283,   284,
     285,   286,   287,   288,   289,   290,   291,   292,   293,   294,
     295,   296,   297,   298,   299,   300,   301,   302,   303,   304,
     305,   306,   307,   308,   309,   310,   311,   312,   313,   314,
     315,   316,   317
};
# endif

#define YYPACT_NINF (-115)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-10)

#define yytable_value_is_error(Yyn) \
  0

  /* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
     STATE-NUM.  */
static const yytype_int16 yypact[] =
{
     -37,    44,    89,    39,  -115,   102,  -115,   128,   149,   105,
    -115,   134,    17,  -115,   150,  -115,  -115,   153,  -115,  -115,
    -115,  -115,   148,   152,    17,   189,   208,    29,    17,    29,
     119,  -115,  -115,    61,    15,  -115,   113,    12,    57,  -115,
      29,    17,    61,   210,  -115,  -115,  -115,  -115,  -115,   130,
      29,  -115,  -115,   130,   184,  -115,  -115,   181,   167,   104,
    -115,    27,   132,    29,  -115,   218,    29,    17,  -115,  -115,
     211,   197,  -115,   219,    66,   214,   200,  -115,    99,   201,
    -115,   187,   194,  -115,  -115,    29,  -115,   170,   181,  -115,
    -115,  -115,  -115,  -115,   130,  -115,  -115,  -115,   130,  -115,
    -115,  -115,  -115,  -115,  -115,  -115,    17,    29,    17,    29,
      17,   194,  -115,   147,    61,    20,  -115,  -115,  -115,    75,
    -115,    75,  -115,    29,  -115,    98,  -115,  -115,   181,   191,
     167,  -115,   194,  -115,  -115,  -115,  -115,  -115,  -115,   192,
    -115,   196,   226,   102,   202,   102,   199,  -115,  -115,  -115,
     194,    29,    17,  -115,  -115,  -115,  -115,   190,    36,   171,
    -115,    67,    20,   151,  -115,  -115,  -115,   186,    75,   102,
    -115,  -115,    17,    36,   185,  -115,  -115,  -115,  -115,    75,
    -115
};

  /* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
     Performed when YYTABLE does not specify something else to do.  Zero
     means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       0,     0,     0,     0,     1,     0,    13,     0,     0,     0,
      14,     0,     0,    66,     0,    71,    76,     0,    64,    69,
      74,    79,    29,     0,     0,     0,     0,     0,     0,     0,
       0,    87,    92,     0,     0,    61,     0,     0,     0,     2,
       0,     0,     0,     0,    91,     5,     3,     6,     7,     0,
       0,     4,    33,     0,    34,    45,    35,    50,    60,     0,
      95,     0,     0,     0,    32,     0,     0,     0,    82,    80,
       0,     0,    68,     0,     0,     0,     0,    73,     0,     0,
      78,     0,    27,    83,    84,     0,    37,     0,    49,    39,
      40,    43,    41,    42,     0,    46,    47,    48,     0,    52,
      55,    53,    56,    57,    54,    58,     0,     0,     0,     0,
       0,    86,    31,     0,     0,     0,    67,    62,    63,     0,
      72,     0,    77,     0,    38,     0,    36,    44,    51,    94,
      59,    96,    89,    88,    30,    81,     9,    12,    11,     0,
      65,    15,     0,     0,     0,     0,     0,    20,    70,    75,
      28,     0,     0,    85,     8,    10,    23,     0,     0,     0,
      25,     0,     0,     0,    93,    16,    18,     0,     0,     0,
      22,    17,     0,     0,     0,    24,    26,    90,    19,     0,
      21
};

  /* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -115,  -115,  -115,  -110,   -94,    -1,   -52,  -115,  -114,    65,
    -115,   169,   -12,   -21,   -11,  -115,   -15,  -115,   129,  -115,
     -19,  -115,  -115,  -115,  -115,   163,  -115,  -115,   204,  -115,
    -115,   203,   205,   -39,  -115,   -22,  -115,  -115
};

  /* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
      -1,     2,    52,    53,   146,   159,   147,   167,   148,   160,
     161,    81,    54,    55,    56,    94,    57,    98,    58,   107,
      82,    36,    17,    71,    34,    18,    76,    37,    19,    79,
      38,    20,    21,    69,    32,    33,   153,    61
};

  /* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
     positive, shift that token.  If negative, reduce the rule whose
     number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      30,    31,    42,    84,     7,   139,    60,   149,    59,   139,
      62,   139,    30,    31,     1,    75,    30,    31,    70,    83,
      22,   140,    23,   136,   137,   138,    47,    48,    86,    30,
      31,    87,    22,    45,    46,    47,    48,    78,    88,   141,
     137,   138,    47,    48,   111,   114,    12,     3,   139,    12,
      49,    24,   139,   108,   175,    30,    31,    50,   139,    25,
       6,    26,    27,   139,   143,   180,   125,     5,   171,   139,
      28,    16,    15,   127,    16,   135,    51,    29,   141,   137,
     138,    47,    48,   128,   129,   109,   131,    67,   133,     4,
     132,    12,   142,   169,    30,    31,    30,    31,    30,    31,
      12,    68,    13,   143,   150,     6,   166,   170,   144,    99,
     100,   101,   102,   103,   104,    99,   100,   101,   102,   103,
     104,   178,   105,    15,     8,    16,   121,   145,   105,    63,
     164,    11,   163,    22,    45,    46,    64,    65,    73,    74,
      30,    31,   157,    99,   100,   101,   102,   103,   104,    66,
     177,    49,    10,     8,   151,    35,   105,     9,    50,   106,
      30,    31,    99,   100,   101,   102,   103,   104,    12,   110,
      13,    39,   123,    95,    96,   105,    40,    51,   134,    41,
      14,    99,   100,   101,   102,   103,   104,    97,   172,    89,
      90,    15,    43,    16,   105,   154,     8,   155,   168,   126,
      91,    64,    65,    92,    93,    99,   100,   101,   102,   103,
     104,   173,   123,    44,    66,     8,   124,   174,   105,   165,
      85,   112,   115,   116,   117,   119,   120,   122,    -9,   156,
     152,   162,   158,   179,   176,   113,   130,   118,    72,     0,
      77,     0,     0,    80
};

static const yytype_int16 yycheck[] =
{
      12,    12,    24,    42,     5,   115,    28,   121,    27,   119,
      29,   121,    24,    24,    51,     3,    28,    28,     3,    41,
       3,   115,     5,     3,     4,     5,     6,     7,    49,    41,
      41,    50,     3,     4,     5,     6,     7,    38,    53,     3,
       4,     5,     6,     7,    63,    67,    34,     3,   158,    34,
      21,    34,   162,    26,   168,    67,    67,    28,   168,    42,
       3,    44,    45,   173,    28,   179,    85,    28,   162,   179,
      53,    59,    57,    94,    59,   114,    47,    60,     3,     4,
       5,     6,     7,    98,   106,    58,   108,    26,   110,     0,
     109,    34,    17,    26,   106,   106,   108,   108,   110,   110,
      34,    40,    36,    28,   123,     3,   158,    40,    33,    11,
      12,    13,    14,    15,    16,    11,    12,    13,    14,    15,
      16,   173,    24,    57,    25,    59,    27,    52,    24,    10,
     152,    26,   151,     3,     4,     5,    17,    18,    25,    26,
     152,   152,   143,    11,    12,    13,    14,    15,    16,    30,
     172,    21,     3,    25,    56,     5,    24,    29,    28,    55,
     172,   172,    11,    12,    13,    14,    15,    16,    34,    37,
      36,    18,    25,     6,     7,    24,    28,    47,    31,    27,
      46,    11,    12,    13,    14,    15,    16,    20,    37,     8,
       9,    57,     3,    59,    24,     3,    25,     5,    27,    29,
      19,    17,    18,    22,    23,    11,    12,    13,    14,    15,
      16,    25,    25,     5,    30,    25,    29,    31,    24,    29,
      10,     3,    11,    26,     5,    11,    26,    26,    32,     3,
      39,    32,    30,    48,   169,    66,   107,    74,    34,    -1,
      37,    -1,    -1,    38
};

  /* YYSTOS[STATE-NUM] -- The (internal number of the) accessing
     symbol of state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,    51,    64,     3,     0,    28,     3,    68,    25,    29,
       3,    26,    34,    36,    46,    57,    59,    85,    88,    91,
      94,    95,     3,     5,    34,    42,    44,    45,    53,    60,
      75,    77,    97,    98,    87,     5,    84,    90,    93,    18,
      28,    27,    98,     3,     5,     4,     5,     6,     7,    21,
      28,    47,    65,    66,    75,    76,    77,    79,    81,    83,
      98,   100,    83,    10,    17,    18,    30,    26,    40,    96,
       3,    86,    91,    25,    26,     3,    89,    94,    68,    92,
      95,    74,    83,    98,    96,    10,    76,    83,    79,     8,
       9,    19,    22,    23,    78,     6,     7,    20,    80,    11,
      12,    13,    14,    15,    16,    24,    55,    82,    26,    58,
      37,    83,     3,    74,    98,    11,    26,     5,    88,    11,
      26,    27,    26,    25,    29,    83,    29,    76,    79,    98,
      81,    98,    83,    98,    31,    96,     3,     4,     5,    66,
      67,     3,    17,    28,    33,    52,    67,    69,    71,    71,
      83,    56,    39,    99,     3,     5,     3,    68,    30,    68,
      72,    73,    32,    83,    98,    29,    69,    70,    27,    26,
      40,    67,    37,    25,    31,    71,    72,    98,    69,    48,
      71
};

  /* YYR1[YYN] -- Symbol number of symbol that rule YYN derives.  */
static const yytype_int8 yyr1[] =
{
       0,    63,    64,    65,    65,    65,    66,    66,    67,    67,
      67,    67,    67,    68,    68,    69,    69,    69,    70,    70,
      71,    71,    71,    71,    72,    73,    73,    74,    74,    75,
      75,    75,    75,    76,    76,    76,    76,    76,    77,    78,
      78,    78,    78,    78,    79,    79,    80,    80,    80,    81,
      81,    81,    82,    82,    82,    82,    82,    82,    82,    83,
      83,    84,    84,    85,    85,    86,    87,    87,    88,    88,
      89,    90,    90,    91,    91,    92,    93,    93,    94,    94,
      95,    96,    96,    97,    98,    98,    98,    98,    98,    98,
      98,    98,    98,    99,    99,   100,   100
};

  /* YYR2[YYN] -- Number of symbols on the right hand side of rule YYN.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     8,     1,     1,     1,     1,     1,     2,     1,
       2,     1,     1,     1,     3,     1,     3,     3,     1,     3,
       1,     6,     3,     2,     3,     1,     3,     1,     3,     1,
       4,     3,     2,     1,     1,     1,     3,     2,     4,     1,
       1,     1,     1,     1,     3,     1,     1,     1,     1,     2,
       1,     3,     1,     1,     1,     1,     1,     1,     1,     3,
       1,     1,     3,     4,     1,     3,     0,     3,     3,     1,
       3,     0,     3,     3,     1,     3,     0,     3,     3,     1,
       3,     3,     1,     3,     3,     5,     3,     1,     4,     4,
       8,     2,     1,     2,     0,     1,     3
};


#define yyerrok         (yyerrstatus = 0)
#define yyclearin       (yychar = YYEMPTY)
#define YYEMPTY         (-2)
#define YYEOF           0

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab


#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)                                    \
  do                                                              \
    if (yychar == YYEMPTY)                                        \
      {                                                           \
        yychar = (Token);                                         \
        yylval = (Value);                                         \
        YYPOPSTACK (yylen);                                       \
        yystate = *yyssp;                                         \
        goto yybackup;                                            \
      }                                                           \
    else                                                          \
      {                                                           \
        yyerror (YY_("syntax error: cannot back up")); \
        YYERROR;                                                  \
      }                                                           \
  while (0)

/* Error token number */
#define YYTERROR        1
#define YYERRCODE       256



/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)                        \
do {                                            \
  if (yydebug)                                  \
    YYFPRINTF Args;                             \
} while (0)

/* This macro is provided for backward compatibility. */
#ifndef YY_LOCATION_PRINT
# define YY_LOCATION_PRINT(File, Loc) ((void) 0)
#endif


# define YY_SYMBOL_PRINT(Title, Type, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Type, Value); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo, int yytype, YYSTYPE const * const yyvaluep)
{
  FILE *yyoutput = yyo;
  YYUSE (yyoutput);
  if (!yyvaluep)
    return;
# ifdef YYPRINT
  if (yytype < YYNTOKENS)
    YYPRINT (yyo, yytoknum[yytype], *yyvaluep);
# endif
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YYUSE (yytype);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/*---------------------------.
| Print this symbol on YYO.  |
`---------------------------*/

static void
yy_symbol_print (FILE *yyo, int yytype, YYSTYPE const * const yyvaluep)
{
  YYFPRINTF (yyo, "%s %s (",
             yytype < YYNTOKENS ? "token" : "nterm", yytname[yytype]);

  yy_symbol_value_print (yyo, yytype, yyvaluep);
  YYFPRINTF (yyo, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

static void
yy_stack_print (yy_state_t *yybottom, yy_state_t *yytop)
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)                            \
do {                                                            \
  if (yydebug)                                                  \
    yy_stack_print ((Bottom), (Top));                           \
} while (0)


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

static void
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp, int yyrule)
{
  int yylno = yyrline[yyrule];
  int yynrhs = yyr2[yyrule];
  int yyi;
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %d):\n",
             yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr,
                       yystos[+yyssp[yyi + 1 - yynrhs]],
                       &yyvsp[(yyi + 1) - (yynrhs)]
                                              );
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, Rule); \
} while (0)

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
#ifndef YYINITDEPTH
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
#   define yystrlen(S) (YY_CAST (YYPTRDIFF_T, strlen (S)))
#  else
/* Return the length of YYSTR.  */
static YYPTRDIFF_T
yystrlen (const char *yystr)
{
  YYPTRDIFF_T yylen;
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
static char *
yystpcpy (char *yydest, const char *yysrc)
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
static YYPTRDIFF_T
yytnamerr (char *yyres, const char *yystr)
{
  if (*yystr == '"')
    {
      YYPTRDIFF_T yyn = 0;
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
            else
              goto append;

          append:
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

  if (yyres)
    return yystpcpy (yyres, yystr) - yyres;
  else
    return yystrlen (yystr);
}
# endif

/* Copy into *YYMSG, which is of size *YYMSG_ALLOC, an error message
   about the unexpected token YYTOKEN for the state stack whose top is
   YYSSP.

   Return 0 if *YYMSG was successfully written.  Return 1 if *YYMSG is
   not large enough to hold the message.  In that case, also set
   *YYMSG_ALLOC to the required number of bytes.  Return 2 if the
   required number of bytes is too large to store.  */
static int
yysyntax_error (YYPTRDIFF_T *yymsg_alloc, char **yymsg,
                yy_state_t *yyssp, int yytoken)
{
  enum { YYERROR_VERBOSE_ARGS_MAXIMUM = 5 };
  /* Internationalized format string. */
  const char *yyformat = YY_NULLPTR;
  /* Arguments of yyformat: reported tokens (one for the "unexpected",
     one per "expected"). */
  char const *yyarg[YYERROR_VERBOSE_ARGS_MAXIMUM];
  /* Actual size of YYARG. */
  int yycount = 0;
  /* Cumulated lengths of YYARG.  */
  YYPTRDIFF_T yysize = 0;

  /* There are many possibilities here to consider:
     - If this state is a consistent state with a default action, then
       the only way this function was invoked is if the default action
       is an error action.  In that case, don't check for expected
       tokens because there are none.
     - The only way there can be no lookahead present (in yychar) is if
       this state is a consistent state with a default action.  Thus,
       detecting the absence of a lookahead is sufficient to determine
       that there is no unexpected or expected token to report.  In that
       case, just report a simple "syntax error".
     - Don't assume there isn't a lookahead just because this state is a
       consistent state with a default action.  There might have been a
       previous inconsistent state, consistent state with a non-default
       action, or user semantic action that manipulated yychar.
     - Of course, the expected token list depends on states to have
       correct lookahead information, and it depends on the parser not
       to perform extra reductions after fetching a lookahead from the
       scanner and before detecting a syntax error.  Thus, state merging
       (from LALR or IELR) and default reductions corrupt the expected
       token list.  However, the list is correct for canonical LR with
       one exception: it will still contain any token that will not be
       accepted due to an error action in a later state.
  */
  if (yytoken != YYEMPTY)
    {
      int yyn = yypact[+*yyssp];
      YYPTRDIFF_T yysize0 = yytnamerr (YY_NULLPTR, yytname[yytoken]);
      yysize = yysize0;
      yyarg[yycount++] = yytname[yytoken];
      if (!yypact_value_is_default (yyn))
        {
          /* Start YYX at -YYN if negative to avoid negative indexes in
             YYCHECK.  In other words, skip the first -YYN actions for
             this state because they are default actions.  */
          int yyxbegin = yyn < 0 ? -yyn : 0;
          /* Stay within bounds of both yycheck and yytname.  */
          int yychecklim = YYLAST - yyn + 1;
          int yyxend = yychecklim < YYNTOKENS ? yychecklim : YYNTOKENS;
          int yyx;

          for (yyx = yyxbegin; yyx < yyxend; ++yyx)
            if (yycheck[yyx + yyn] == yyx && yyx != YYTERROR
                && !yytable_value_is_error (yytable[yyx + yyn]))
              {
                if (yycount == YYERROR_VERBOSE_ARGS_MAXIMUM)
                  {
                    yycount = 1;
                    yysize = yysize0;
                    break;
                  }
                yyarg[yycount++] = yytname[yyx];
                {
                  YYPTRDIFF_T yysize1
                    = yysize + yytnamerr (YY_NULLPTR, yytname[yyx]);
                  if (yysize <= yysize1 && yysize1 <= YYSTACK_ALLOC_MAXIMUM)
                    yysize = yysize1;
                  else
                    return 2;
                }
              }
        }
    }

  switch (yycount)
    {
# define YYCASE_(N, S)                      \
      case N:                               \
        yyformat = S;                       \
      break
    default: /* Avoid compiler warnings. */
      YYCASE_(0, YY_("syntax error"));
      YYCASE_(1, YY_("syntax error, unexpected %s"));
      YYCASE_(2, YY_("syntax error, unexpected %s, expecting %s"));
      YYCASE_(3, YY_("syntax error, unexpected %s, expecting %s or %s"));
      YYCASE_(4, YY_("syntax error, unexpected %s, expecting %s or %s or %s"));
      YYCASE_(5, YY_("syntax error, unexpected %s, expecting %s or %s or %s or %s"));
# undef YYCASE_
    }

  {
    /* Don't count the "%s"s in the final size, but reserve room for
       the terminator.  */
    YYPTRDIFF_T yysize1 = yysize + (yystrlen (yyformat) - 2 * yycount) + 1;
    if (yysize <= yysize1 && yysize1 <= YYSTACK_ALLOC_MAXIMUM)
      yysize = yysize1;
    else
      return 2;
  }

  if (*yymsg_alloc < yysize)
    {
      *yymsg_alloc = 2 * yysize;
      if (! (yysize <= *yymsg_alloc
             && *yymsg_alloc <= YYSTACK_ALLOC_MAXIMUM))
        *yymsg_alloc = YYSTACK_ALLOC_MAXIMUM;
      return 1;
    }

  /* Avoid sprintf, as that infringes on the user's name space.
     Don't have undefined behavior even if the translation
     produced a string with the wrong number of "%s"s.  */
  {
    char *yyp = *yymsg;
    int yyi = 0;
    while ((*yyp = *yyformat) != '\0')
      if (*yyp == '%' && yyformat[1] == 's' && yyi < yycount)
        {
          yyp += yytnamerr (yyp, yyarg[yyi++]);
          yyformat += 2;
        }
      else
        {
          ++yyp;
          ++yyformat;
        }
  }
  return 0;
}
#endif /* YYERROR_VERBOSE */

/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg, int yytype, YYSTYPE *yyvaluep)
{
  YYUSE (yyvaluep);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yytype, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YYUSE (yytype);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}




/* The lookahead symbol.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;
/* Number of syntax errors so far.  */
int yynerrs;


/*----------.
| yyparse.  |
`----------*/

int
yyparse (void)
{
    yy_state_fast_t yystate;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus;

    /* The stacks and their tools:
       'yyss': related to states.
       'yyvs': related to semantic values.

       Refer to the stacks through separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* The state stack.  */
    yy_state_t yyssa[YYINITDEPTH];
    yy_state_t *yyss;
    yy_state_t *yyssp;

    /* The semantic value stack.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs;
    YYSTYPE *yyvsp;

    YYPTRDIFF_T yystacksize;

  int yyn;
  int yyresult;
  /* Lookahead token as an internal (translated) token number.  */
  int yytoken = 0;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;

#if YYERROR_VERBOSE
  /* Buffer for error messages, and its allocated size.  */
  char yymsgbuf[128];
  char *yymsg = yymsgbuf;
  YYPTRDIFF_T yymsg_alloc = sizeof yymsgbuf;
#endif

#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  yyssp = yyss = yyssa;
  yyvsp = yyvs = yyvsa;
  yystacksize = YYINITDEPTH;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yystate = 0;
  yyerrstatus = 0;
  yynerrs = 0;
  yychar = YYEMPTY; /* Cause a token to be read.  */
  goto yysetstate;


/*------------------------------------------------------------.
| yynewstate -- push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;


/*--------------------------------------------------------------------.
| yysetstate -- set current state (the top of the stack) to yystate.  |
`--------------------------------------------------------------------*/
yysetstate:
  YYDPRINTF ((stderr, "Entering state %d\n", yystate));
  YY_ASSERT (0 <= yystate && yystate < YYNSTATES);
  YY_IGNORE_USELESS_CAST_BEGIN
  *yyssp = YY_CAST (yy_state_t, yystate);
  YY_IGNORE_USELESS_CAST_END

  if (yyss + yystacksize - 1 <= yyssp)
#if !defined yyoverflow && !defined YYSTACK_RELOCATE
    goto yyexhaustedlab;
#else
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYPTRDIFF_T yysize = yyssp - yyss + 1;

# if defined yyoverflow
      {
        /* Give user a chance to reallocate the stack.  Use copies of
           these so that the &'s don't force the real ones into
           memory.  */
        yy_state_t *yyss1 = yyss;
        YYSTYPE *yyvs1 = yyvs;

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
      }
# else /* defined YYSTACK_RELOCATE */
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
        goto yyexhaustedlab;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
        yystacksize = YYMAXDEPTH;

      {
        yy_state_t *yyss1 = yyss;
        union yyalloc *yyptr =
          YY_CAST (union yyalloc *,
                   YYSTACK_ALLOC (YY_CAST (YYSIZE_T, YYSTACK_BYTES (yystacksize))));
        if (! yyptr)
          goto yyexhaustedlab;
        YYSTACK_RELOCATE (yyss_alloc, yyss);
        YYSTACK_RELOCATE (yyvs_alloc, yyvs);
# undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;

      YY_IGNORE_USELESS_CAST_BEGIN
      YYDPRINTF ((stderr, "Stack size increased to %ld\n",
                  YY_CAST (long, yystacksize)));
      YY_IGNORE_USELESS_CAST_END

      if (yyss + yystacksize - 1 <= yyssp)
        YYABORT;
    }
#endif /* !defined yyoverflow && !defined YYSTACK_RELOCATE */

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
  if (yypact_value_is_default (yyn))
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either YYEMPTY or YYEOF or a valid lookahead symbol.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token: "));
      yychar = yylex ();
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
      if (yytable_value_is_error (yyn))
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
  yystate = yyn;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

  /* Discard the shifted token.  */
  yychar = YYEMPTY;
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
| yyreduce -- do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     '$$ = $1'.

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
#line 88 "parse.y"
                                                        { parseresult = makeprogram(yyvsp[-6], yyvsp[-4], yyvsp[-1]); }
#line 1625 "y.tab.c"
    break;

  case 4:
#line 91 "parse.y"
                        { yyval = makeintc(0); yyval->basicdt = POINTER; }
#line 1631 "y.tab.c"
    break;

  case 8:
#line 97 "parse.y"
                                    { yyval = unaryop(yyvsp[-1], findid(yyvsp[0])); }
#line 1637 "y.tab.c"
    break;

  case 9:
#line 98 "parse.y"
                               { yyval = findid(yyvsp[0]); }
#line 1643 "y.tab.c"
    break;

  case 10:
#line 99 "parse.y"
                                { yyval = unaryop(yyvsp[-1], yyvsp[0]); }
#line 1649 "y.tab.c"
    break;

  case 13:
#line 103 "parse.y"
                               { yyval = copytok(yyvsp[0]); }
#line 1655 "y.tab.c"
    break;

  case 14:
#line 104 "parse.y"
                                             { yyval = cons(copytok(yyvsp[0]), yyvsp[-2]); }
#line 1661 "y.tab.c"
    break;

  case 15:
#line 106 "parse.y"
                               { yyval = findtype(yyvsp[0]); }
#line 1667 "y.tab.c"
    break;

  case 16:
#line 107 "parse.y"
                                          { yyval = instenum(yyvsp[-1]); }
#line 1673 "y.tab.c"
    break;

  case 17:
#line 108 "parse.y"
                                             { yyval = instdotdot(yyvsp[-2], yyvsp[-1], yyvsp[0]); }
#line 1679 "y.tab.c"
    break;

  case 19:
#line 111 "parse.y"
                                                       { yyval = cons(yyvsp[0], yyvsp[-2]); }
#line 1685 "y.tab.c"
    break;

  case 21:
#line 115 "parse.y"
                      { TOKEN cur = yyvsp[-3]; TOKEN res = yyvsp[0]; while (cur != NULL) { res = instarray(cur, res); cur = cur->link; } yyval = res; }
#line 1691 "y.tab.c"
    break;

  case 22:
#line 116 "parse.y"
                                          { yyval = instrec(yyvsp[-2], yyvsp[-1]); }
#line 1697 "y.tab.c"
    break;

  case 23:
#line 117 "parse.y"
                                     { yyval = instpoint(yyvsp[-1], yyvsp[0]); }
#line 1703 "y.tab.c"
    break;

  case 24:
#line 119 "parse.y"
                                       { yyval = instfields(yyvsp[-2], yyvsp[0]); }
#line 1709 "y.tab.c"
    break;

  case 26:
#line 122 "parse.y"
                                                { yyval = nconc(yyvsp[-2], yyvsp[0]); }
#line 1715 "y.tab.c"
    break;

  case 28:
#line 125 "parse.y"
                                               { yyval = cons(yyvsp[-2], yyvsp[0]); }
#line 1721 "y.tab.c"
    break;

  case 29:
#line 127 "parse.y"
                                                         { yyval = findid(yyvsp[0]); }
#line 1727 "y.tab.c"
    break;

  case 30:
#line 128 "parse.y"
                                                         { yyval = arrayref(yyvsp[-3], yyvsp[-2], yyvsp[-1], yyvsp[0]); }
#line 1733 "y.tab.c"
    break;

  case 31:
#line 129 "parse.y"
                                                         { yyval = reducedot(yyvsp[-2], makeop(DOTOP), yyvsp[0]); }
#line 1739 "y.tab.c"
    break;

  case 32:
#line 130 "parse.y"
                                                         { yyval = dopoint(yyvsp[-1], makeop(POINTEROP)); }
#line 1745 "y.tab.c"
    break;

  case 36:
#line 135 "parse.y"
                                                { yyval = yyvsp[-1]; }
#line 1751 "y.tab.c"
    break;

  case 37:
#line 136 "parse.y"
                                                { yyval = unaryop(yyvsp[-1], yyvsp[0]); }
#line 1757 "y.tab.c"
    break;

  case 38:
#line 138 "parse.y"
                                                        { yyval = makefuncall(makeop(FUNCALLOP), yyvsp[-3], yyvsp[-1]); }
#line 1763 "y.tab.c"
    break;

  case 44:
#line 142 "parse.y"
                                         { yyval = binop(yyvsp[-1], yyvsp[-2], yyvsp[0]); }
#line 1769 "y.tab.c"
    break;

  case 49:
#line 147 "parse.y"
                              { yyval = unaryop(yyvsp[-1], yyvsp[0]); }
#line 1775 "y.tab.c"
    break;

  case 51:
#line 149 "parse.y"
                                                   { yyval = binop(yyvsp[-1], yyvsp[-2], yyvsp[0]); }
#line 1781 "y.tab.c"
    break;

  case 59:
#line 153 "parse.y"
                                                            { yyval = binop(yyvsp[-1], yyvsp[-2], yyvsp[0]); }
#line 1787 "y.tab.c"
    break;

  case 60:
#line 154 "parse.y"
                                                            { yyval = yyvsp[0]; }
#line 1793 "y.tab.c"
    break;

  case 61:
#line 157 "parse.y"
                            { instlabel(yyvsp[0]); yyval = yyvsp[0]; }
#line 1799 "y.tab.c"
    break;

  case 62:
#line 158 "parse.y"
                                         { instlabel(yyvsp[0]); yyval = yyvsp[-2]; }
#line 1805 "y.tab.c"
    break;

  case 63:
#line 160 "parse.y"
                                                   { yyval = yyvsp[0]; }
#line 1811 "y.tab.c"
    break;

  case 65:
#line 163 "parse.y"
                                           { instconst(yyvsp[-2], yyvsp[0]); yyval = yyvsp[-2]; }
#line 1817 "y.tab.c"
    break;

  case 67:
#line 166 "parse.y"
                                             { yyval = cons(yyvsp[-1], yyvsp[-2]); }
#line 1823 "y.tab.c"
    break;

  case 68:
#line 168 "parse.y"
                                           { yyval = yyvsp[0]; }
#line 1829 "y.tab.c"
    break;

  case 70:
#line 171 "parse.y"
                                       { insttype(yyvsp[-2], yyvsp[0]); yyval = yyvsp[-2]; }
#line 1835 "y.tab.c"
    break;

  case 72:
#line 174 "parse.y"
                                             { yyval = cons(yyvsp[-1], yyvsp[-2]); }
#line 1841 "y.tab.c"
    break;

  case 73:
#line 176 "parse.y"
                                          { yyval = yyvsp[0]; }
#line 1847 "y.tab.c"
    break;

  case 75:
#line 179 "parse.y"
                                       { instvars(yyvsp[-2], yyvsp[0]); yyval = yyvsp[-2]; }
#line 1853 "y.tab.c"
    break;

  case 77:
#line 182 "parse.y"
                                             { yyval = cons(yyvsp[-1], yyvsp[-2]); }
#line 1859 "y.tab.c"
    break;

  case 78:
#line 184 "parse.y"
                                        { yyval = yyvsp[0]; }
#line 1865 "y.tab.c"
    break;

  case 80:
#line 187 "parse.y"
                                                 { yyval = makeprogn(yyvsp[-2], cons(yyvsp[-1], yyvsp[0])); }
#line 1871 "y.tab.c"
    break;

  case 81:
#line 189 "parse.y"
                                                   { yyval = cons(yyvsp[-1], yyvsp[0]); }
#line 1877 "y.tab.c"
    break;

  case 82:
#line 190 "parse.y"
                                                   { yyval = NULL; }
#line 1883 "y.tab.c"
    break;

  case 83:
#line 192 "parse.y"
                                           { yyval = dolabel(yyvsp[-2], yyvsp[-1], yyvsp[0]); }
#line 1889 "y.tab.c"
    break;

  case 84:
#line 194 "parse.y"
                                                       { yyval = makeprogn(yyvsp[-2],cons(yyvsp[-1], yyvsp[0])); }
#line 1895 "y.tab.c"
    break;

  case 85:
#line 195 "parse.y"
                                                       { yyval = makeif(yyvsp[-4], yyvsp[-3], yyvsp[-1], yyvsp[0]); }
#line 1901 "y.tab.c"
    break;

  case 86:
#line 196 "parse.y"
                                                       { yyval = binop(yyvsp[-1], yyvsp[-2], yyvsp[0]); }
#line 1907 "y.tab.c"
    break;

  case 88:
#line 198 "parse.y"
                                                       { yyval = makewhile(yyvsp[-3], yyvsp[-2], yyvsp[-1], yyvsp[0]); }
#line 1913 "y.tab.c"
    break;

  case 89:
#line 199 "parse.y"
                                                           { yyval = makerepeat(yyvsp[-3], yyvsp[-2], yyvsp[-1], yyvsp[0]); }
#line 1919 "y.tab.c"
    break;

  case 90:
#line 201 "parse.y"
                                { yyval = makefor(1, yyvsp[-7], binop(yyvsp[-5], findid(yyvsp[-6]), yyvsp[-4]), yyvsp[-3], yyvsp[-2], yyvsp[-1], yyvsp[0]); }
#line 1925 "y.tab.c"
    break;

  case 91:
#line 202 "parse.y"
                                                   { yyval = dogoto(yyvsp[-1], yyvsp[0]); }
#line 1931 "y.tab.c"
    break;

  case 93:
#line 205 "parse.y"
                                                    { yyval = yyvsp[0]; }
#line 1937 "y.tab.c"
    break;

  case 94:
#line 206 "parse.y"
                                                       { yyval = NULL; }
#line 1943 "y.tab.c"
    break;

  case 96:
#line 209 "parse.y"
                                                        { yyval = cons(yyvsp[0], yyvsp[-2]); }
#line 1949 "y.tab.c"
    break;


#line 1953 "y.tab.c"

      default: break;
    }
  /* User semantic actions sometimes alter yychar, and that requires
     that yytoken be updated with the new translation.  We take the
     approach of translating immediately before every use of yytoken.
     One alternative is translating here after every semantic action,
     but that translation would be missed if the semantic action invokes
     YYABORT, YYACCEPT, or YYERROR immediately after altering yychar or
     if it invokes YYBACKUP.  In the case of YYABORT or YYACCEPT, an
     incorrect destructor might then be invoked immediately.  In the
     case of YYERROR or YYBACKUP, subsequent parser actions might lead
     to an incorrect destructor call or verbose syntax error message
     before the lookahead is translated.  */
  YY_SYMBOL_PRINT ("-> $$ =", yyr1[yyn], &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);

  *++yyvsp = yyval;

  /* Now 'shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */
  {
    const int yylhs = yyr1[yyn] - YYNTOKENS;
    const int yyi = yypgoto[yylhs] + *yyssp;
    yystate = (0 <= yyi && yyi <= YYLAST && yycheck[yyi] == *yyssp
               ? yytable[yyi]
               : yydefgoto[yylhs]);
  }

  goto yynewstate;


/*--------------------------------------.
| yyerrlab -- here on detecting error.  |
`--------------------------------------*/
yyerrlab:
  /* Make sure we have latest lookahead translation.  See comments at
     user semantic actions for why this is necessary.  */
  yytoken = yychar == YYEMPTY ? YYEMPTY : YYTRANSLATE (yychar);

  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
#if ! YYERROR_VERBOSE
      yyerror (YY_("syntax error"));
#else
# define YYSYNTAX_ERROR yysyntax_error (&yymsg_alloc, &yymsg, \
                                        yyssp, yytoken)
      {
        char const *yymsgp = YY_("syntax error");
        int yysyntax_error_status;
        yysyntax_error_status = YYSYNTAX_ERROR;
        if (yysyntax_error_status == 0)
          yymsgp = yymsg;
        else if (yysyntax_error_status == 1)
          {
            if (yymsg != yymsgbuf)
              YYSTACK_FREE (yymsg);
            yymsg = YY_CAST (char *, YYSTACK_ALLOC (YY_CAST (YYSIZE_T, yymsg_alloc)));
            if (!yymsg)
              {
                yymsg = yymsgbuf;
                yymsg_alloc = sizeof yymsgbuf;
                yysyntax_error_status = 2;
              }
            else
              {
                yysyntax_error_status = YYSYNTAX_ERROR;
                yymsgp = yymsg;
              }
          }
        yyerror (yymsgp);
        if (yysyntax_error_status == 2)
          goto yyexhaustedlab;
      }
# undef YYSYNTAX_ERROR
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
  /* Pacify compilers when the user code never invokes YYERROR and the
     label yyerrorlab therefore never appears in user code.  */
  if (0)
    YYERROR;

  /* Do not reclaim the symbols of the rule whose action triggered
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
  yyerrstatus = 3;      /* Each real token shifted decrements this.  */

  for (;;)
    {
      yyn = yypact[yystate];
      if (!yypact_value_is_default (yyn))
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

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END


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


#if !defined yyoverflow || YYERROR_VERBOSE
/*-------------------------------------------------.
| yyexhaustedlab -- memory exhaustion comes here.  |
`-------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  /* Fall through.  */
#endif


/*-----------------------------------------------------.
| yyreturn -- parsing is finished, return the result.  |
`-----------------------------------------------------*/
yyreturn:
  if (yychar != YYEMPTY)
    {
      /* Make sure we have latest lookahead translation.  See comments at
         user semantic actions for why this is necessary.  */
      yytoken = YYTRANSLATE (yychar);
      yydestruct ("Cleanup: discarding lookahead",
                  yytoken, &yylval);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  yystos[+*yyssp], yyvsp);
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
  return yyresult;
}
#line 211 "parse.y"


/* You should add your own debugging flags below, and add debugging
   printouts to your programs.

   You will want to change DEBUG to turn off printouts once things
   are working.

   To add more flags, use the next power of 2: the next one would be 32.
   To turn on all flags, set DEBUG to the next power of 2, minus 1.
  */

#define DEBUG        0        /* set bits here for debugging, 0 = off  */
#define DB_CONS         1             /* bit to trace cons */
#define DB_BINOP        2             /* bit to trace binop */
#define DB_MAKEIF       4             /* bit to trace makeif */
#define DB_MAKEPROGN    8             /* bit to trace makeprogn */
#define DB_PARSERES    16             /* bit to trace parseresult */
#define DB_UNOP        32             /* bit to trace unaryop */
#define DB_FOR         64             /* bit to trace for */
#define DB_LABGOTO    128             /* bit to trace makelabel and dogoto */
#define DB_INSTVARS   256             /* bit to trace instvars */
#define DB_INSTCONST  512             /* bit to trace instconst */
#define DB_FINDID    1024
#define DB_DOPOINT   2048


int labelnumber = 0;  /* internal label counter */
int labelmap[10000];

/* Find label index given a user label.
   Returns -1 if not found. */
static int labelmapping(int user) {
  for (int i = 0; i < labelnumber; ++i) {
    if (labelmap[i] == user) return i;
  }
  return -1;
}

TOKEN cons(TOKEN item, TOKEN list)           /* add item to front of list */
  { item->link = list;
   if (DEBUG & DB_CONS)
     { printf("cons\n");
      dbugprinttok(item);
      /* only print list when it's non-NULL to avoid calling
        dbugprinttok on a NULL pointer (was causing segfaults
        with all debug flags enabled) */
      if (list != NULL) dbugprinttok(list);
     };
    return item;
  }

TOKEN nconc(TOKEN lista, TOKEN listb)    /* destructive append of lists */
  { TOKEN l;
    if (lista == NULL) return listb;
    l = lista;
    while (l->link != NULL) l = l->link;
    l->link = listb;
    return lista;
  }

  /* Reverse a TOKEN linked list (destructive) */
  TOKEN revtok(TOKEN list)
  {
    TOKEN prev = NULL;
    TOKEN cur = list;
    while (cur != NULL) {
      TOKEN nxt = cur->link;
      cur->link = prev;
      prev = cur;
      cur = nxt;
    }
    return prev;
  }

TOKEN makeplus(TOKEN lhs, TOKEN rhs, TOKEN tok)
/* could optimize by returning the actual result if 2 consts */
  { tok->tokentype = OPERATOR;
    tok->whichval = PLUSOP;
    return binop(tok, lhs, rhs);
  }

TOKEN mulint(TOKEN exp, int n)
  { TOKEN inttok = makeintc(n);
    return binop( makeop(TIMESOP), exp, inttok);
  }

TOKEN addint(TOKEN exp, TOKEN off, TOKEN tok)
  { return makeplus(exp, off, tok);
  }

TOKEN addoffs(TOKEN exp, TOKEN off)
  { return addint(exp, off, makeop(PLUSOP));
  }

TOKEN binop(TOKEN op, TOKEN lhs, TOKEN rhs)        /* reduce binary operator */
  { op->operands = lhs;          /* link operands to operator       */
    lhs->link = rhs;             /* link second operand to first    */
    rhs->link = NULL;            /* terminate operand list          */

    int ldt = lhs->basicdt;
    int rdt = rhs->basicdt;
    int opkind = op->whichval;
    
    /* + - * / == != < <= > >= but not := */
    if (opkind >= 1 && opkind <= 11 && opkind != 5) {
      if (ldt == REAL && rdt == INTEGER) {
            TOKEN floatTok = makefloat(rhs);
            
            lhs->link = floatTok;
            rhs = floatTok;   /* for later checks */
            rdt = REAL;
        } else if (ldt == INTEGER && rdt == REAL) {
            TOKEN floatTok = makefloat(lhs);
            floatTok->link = rhs;
            op->operands = floatTok;  /* make floatTok the first operand */
            lhs = floatTok;   /* for later checks */
            ldt = REAL;
        }
        /* result of arith is REAL if either op is REAL */
        if (ldt == REAL || rdt == REAL) op->basicdt = REAL;
    }

    if (opkind == 5) {
      if (ldt == REAL && rdt == INTEGER) {
        TOKEN floatTok = makefloat(rhs);
        
        lhs->link = floatTok;
        rhs = floatTok;   /* for later checks */
        rdt = REAL;
      } else if (ldt == INTEGER && rdt == REAL) {
        /* convert rhs to int via fix */
        TOKEN intTok = makefix(rhs);
        /* dont carry extra link to the old rhs */
        intTok->link = NULL;
        /* link lhs to the fix token */
        lhs->link = intTok;
        /* set rhs to the fix token for later checks */
        rhs = intTok;
        rdt = INTEGER;
        /* result of assignment is the type of the lhs */
        op->basicdt = lhs->basicdt;
      }
      /* result of arith is REAL if either op is REAL */
      if (ldt == REAL || rdt == REAL) op->basicdt = REAL;
    }
    
    if (DEBUG & DB_BINOP)
       { printf("binop\n");
         dbugprinttok(op);
         dbugprinttok(lhs);
         dbugprinttok(rhs);
       };
    return op;
  }

TOKEN unaryop(TOKEN op, TOKEN operand)        /* reduce unary operator */
  { op->operands = operand;      /* link operand to operator        */
    operand->link = NULL;        /* terminate operand list          */
    /* result of unary op is the type of the operand */
    op->basicdt = operand->basicdt;
    if (DEBUG & DB_UNOP) 
       { printf("unop\n");
         dbugprinttok(op);
         dbugprinttok(operand);
       };
    return op;
  }

/**
 * Create an if statement token
 */
TOKEN makeif(TOKEN tok, TOKEN exp, TOKEN thenpart, TOKEN elsepart)
  {  tok->tokentype = OPERATOR;
     tok->whichval = IFOP;

     if (elsepart != NULL) elsepart->link = NULL; // terminate elsepart list

     thenpart->link = elsepart;
     exp->link = thenpart;
     tok->operands = exp;

     if (DEBUG & DB_MAKEIF)
        { printf("makeif\n");
          dbugprinttok(tok);
          dbugprinttok(exp);
          dbugprinttok(thenpart);
          dbugprinttok(elsepart);
        };
     return tok;
   }

/**
 * Create a for statement token
 */
TOKEN makefor(int sign, TOKEN tok, TOKEN asg, TOKEN tokb, TOKEN endexpr,
              TOKEN tokc, TOKEN statement)
{
    TOKEN label = makelabel();
    
    if (DEBUG & DB_FOR) {
        printf("asg->operands:\n");
        dbugprinttok(asg->operands);
    }
    
    // i := 0 (for incr) i := endexpr (for decr)
    TOKEN initAssign;
    if (sign == 1) { // incr loop
        TOKEN vartok = copytok(asg->operands);
        initAssign = binop(makeop(ASSIGNOP), findid(vartok), makeintc(0));
    } else { // decr loop
        TOKEN vartok = copytok(asg->operands);
        initAssign = binop(makeop(ASSIGNOP), findid(vartok), endexpr);
    }
    
    // i <= endexpr (for incr) i >= 0 (for decr)
    TOKEN condit; // allow to continue condition
    if (sign == 1) {
        TOKEN vartok = copytok(asg->operands);
        condit = binop(makeop(LEOP), findid(vartok), endexpr);
    } else {
        TOKEN vartok = copytok(asg->operands);
        condit = binop(makeop(GEOP), findid(vartok), makeintc(0));
    }

    // i := i + 1 (for incr) i := i - 1 (for decr)
    TOKEN incr;
    if (sign == 1) {
        TOKEN vartok1 = copytok(asg->operands);
        TOKEN vartok2 = copytok(asg->operands);
        incr = binop(makeop(ASSIGNOP), findid(vartok1), binop(makeop(PLUSOP), 
                    findid(vartok2), makeintc(1)));
    } else {
        TOKEN vartok1 = copytok(asg->operands);
        TOKEN vartok2 = copytok(asg->operands);
        incr = binop(makeop(ASSIGNOP), findid(vartok1), binop(makeop(MINUSOP), 
                    findid(vartok2), makeintc(1)));
    }

    // label num for goto
    int labelNum = label->operands->intval;
    // return to label stmt
    TOKEN goBack = makegoto(labelNum);
    // loop body
    TOKEN loop = makeprogn(makeop(PROGNOP), cons(statement, cons(incr, cons(goBack, NULL))));
    // if condit check
    TOKEN ifChk = makeif(makeop(IFOP), condit, loop, NULL);

    // final loop struct
    TOKEN res = makeprogn(makeop(PROGNOP), cons(initAssign, cons(label, cons(ifChk, NULL))));

    if (DEBUG & DB_FOR) {
        printf("makefor\n");
        dbugprinttok(res);
    }
    return res;
}

/**
 * Create a repeat statement token
 * put in as placeholder for now
 */
TOKEN makerepeat(TOKEN tok, TOKEN statements, TOKEN tokb, TOKEN expr)
{
    /* label for the beginning of the loop */
    TOKEN label = makelabel();
    int labelNum = label->operands->intval;

    /* goto that jumps back to the label */
    TOKEN goBack = makegoto(labelNum);

    /* if expr */
    TOKEN emptyThen = makeprogn( makeop(PROGNOP), NULL );
    TOKEN ifChk = makeif(makeop(IFOP), expr, emptyThen, goBack);

    /* attach ifChk to the end of the statements list */
    if (statements == NULL) {
      /* label -> ifChk */
      tok = makeprogn(makeop(PROGNOP), cons(label, cons(ifChk, NULL)));
      return tok;
    }

    /* rev statements for correct progn ordering */
    TOKEN prev = ifChk;
    TOKEN cur = statements;

    while (cur != NULL) {
        TOKEN nxt = cur->link;
        cur->link = prev;
        prev = cur;
        cur = nxt;
    }
    TOKEN reversedStatements = prev;

    /* label followed by statements in order */
    tok = makeprogn(makeop(PROGNOP), cons(label, reversedStatements));

    if (DEBUG & DB_FOR) {
        printf("makerepeat\n");
        dbugprinttok(tok);
    }

    return tok;
}

/**
 * Create a while statement token
 * put in as placeholder for now
 */
TOKEN makewhile(TOKEN tok, TOKEN expr, TOKEN tokb, TOKEN statement)
{
    /* label for the beginning of the loop */
    TOKEN label = makelabel();
    int labelNum = label->operands->intval;

    /* goto that jumps back to the label */
    TOKEN goBack = makegoto(labelNum);
    TOKEN thenBody = makeprogn(makeop(PROGNOP), cons(statement, cons(goBack, NULL)));
    /* if expr */
    TOKEN ifChk = makeif(makeop(IFOP), expr, thenBody, NULL);
    /* label followed by ifChk */
    tok = makeprogn(makeop(PROGNOP), cons(label, cons(ifChk, NULL)));
    if (DEBUG & DB_FOR) {
        printf("makewhile\n");
        dbugprinttok(tok);
    }
    return tok;
}

/**
 * Copy a token (shallow copy, except for string)
 */
TOKEN copytok(TOKEN tok) {
    if (tok == NULL) return NULL;
    TOKEN newtok = talloc();
    
    // copy fields
    newtok->tokentype = tok->tokentype;
    newtok->whichval = tok->whichval;
    newtok->intval = tok->intval;
    newtok->realval = tok->realval;
    newtok->basicdt = tok->basicdt;
    
    // copy string
    if (tok->stringval != NULL) {
        strcpy(newtok->stringval, tok->stringval);
    }
    
    // copy symtbl refs
    newtok->symtype = tok->symtype;
    newtok->symentry = tok->symentry;
    
    // init ptrs to NULL
    newtok->link = NULL;
    newtok->operands = NULL;
    
    return newtok;
}

/**
 * Make function call operator token
 */
TOKEN makefuncall(TOKEN tok, TOKEN fn, TOKEN args)
{ // just in case
  if (tok == NULL) tok = makeop(FUNCALLOP);

  /* "new(var)" => "var := new(size)" */
  if (fn && fn->stringval && strcmp(fn->stringval, "new") == 0 && args && args->tokentype == IDENTIFIERTOK) {
    SYMBOL sym = searchst(args->stringval);
    int sz = 0;
    if (sym) {
      SYMBOL type = sym->datatype;
      SYMBOL btyp = NULL;
      if (type) {
        if (type->kind == TYPESYM && type->datatype) {
          if (type->datatype->kind == POINTERSYM && type->datatype->datatype)
            btyp = type->datatype->datatype;
          else btyp = type->datatype;
        } else if (type->kind == POINTERSYM && type->datatype) {
          btyp = type->datatype;
        }

        if (btyp) sz = btyp->size; 
        else sz = type->size;
      }
    }
    /* build funcall for new  */
    TOKEN fnid = findid(fn);
    fnid->link = makeintc(sz);
    tok->tokentype = OPERATOR; 
    tok->whichval = FUNCALLOP; 
    tok->operands = fnid; 
    tok->link = NULL;
    if (fnid != NULL) tok->basicdt = fnid->basicdt;

    return binop(makeop(ASSIGNOP), findid(args), tok);
  }

  /* deal with write/writeln */
  if (fn && fn->stringval && args != NULL && args->link == NULL) {
    /* if (args->basicdt == RECORD) dbugprinttok(args); */
    TOKEN arg = args;
    int bdt = -1; 

    TOKEN fnname = NULL;
    int isln = -1;
    if (strcmp(fn->stringval, "writeln") == 0) isln = 1;
    else if (strcmp(fn->stringval, "write") == 0) isln = 0;

    if (isln >= 0) {
      char *vals[2][3] = { {"writei", "writef", "write"}, {"writelni", "writelnf", "writeln"} };

      if (arg->tokentype == STRINGTOK) bdt = STRINGTYPE;

      if (bdt == -1) {
        if (arg->basicdt == INTEGER || arg->basicdt == REAL || arg->basicdt == STRINGTYPE) {
          bdt = arg->basicdt;
        } else if (arg->tokentype == NUMBERTOK && arg->basicdt == INTEGER) {
          bdt = INTEGER;
        }
      }
      
      if (isln != -1 && bdt >= 0 && bdt <= 2) {
        SYMBOL funct = searchst(vals[isln][bdt]);
        if (funct != NULL) {
          fnname = talloc(); 
          fnname->tokentype = IDENTIFIERTOK; 
          fnname->link = NULL; 
          fnname->operands = NULL;
          strcpy(fnname->stringval, funct->namestring);
          fnname->symtype = funct;
          fnname->basicdt = funct->basicdt;
        }
      }
      if (fnname != NULL) {
        tok->tokentype = OPERATOR; tok->whichval = FUNCALLOP; tok->operands = fnname; fnname->link = args; if (fnname != NULL) tok->basicdt = fnname->basicdt; return tok;
      }
    }
  }

  /* otherwise: */
  tok->tokentype = OPERATOR;
  tok->whichval = FUNCALLOP;
  {
    TOKEN fncopy = copytok(fn);
    TOKEN fnid = findid(fncopy);
    tok->operands = fnid;
    fnid->link = args;
    if (fnid != NULL) tok->basicdt = fnid->basicdt;
  }
  return tok;
}

/**
 * Make operator token
 */
TOKEN makeop(int op)
{
    TOKEN tok;
    tok = talloc();
    tok->tokentype = OPERATOR;
    tok->link = NULL;
    tok->operands = NULL;
    tok->whichval = op;
    return tok;
}

/**
 * Make integer constant token
 */
TOKEN makeintc(int num)
{
    TOKEN tok = talloc();
    tok->tokentype = NUMBERTOK;
    tok->basicdt = INTEGER;
    tok->link = NULL;
    tok->operands = NULL;
    tok->intval = num;
    return tok;
}

/**
 * Create a goto statement token
 * tok is the GOTO token
 * labeltok is the NUMBER token representing the label to go to
 */
TOKEN dogoto(TOKEN tok, TOKEN labeltok)
{
    int label = labeltok->intval;
    if (label < 0) {
        fprintf(stderr, "Error: Negative label number %d\n", label);
        return NULL;
    }
    
    /* create goto tok with label map */
    tok = makegoto(label);

    if (DEBUG & DB_LABGOTO) {
        printf("dogoto\n");
        dbugprinttok(tok);
    }
    return tok;
}

/**
 * Create a goto token with a label number operand
 */
TOKEN makegoto(int label)
{
    TOKEN tok = makeop(GOTOOP);
    /* user label to its internal mapping. If no
       mapping exists use the actual label value */
    int internalLabel = labelmapping(label);
    if (internalLabel < 0) internalLabel = label;
    TOKEN numtok = makeintc(internalLabel);
    tok->operands = numtok;

    if (DEBUG & DB_LABGOTO) {
        printf("makegoto\n");
        dbugprinttok(tok);
    }
    
    return tok;
}

/* dolabel is the action for a label of the form   <number>: <statement>
   tok is a (now) unused token that is recycled. */
TOKEN dolabel(TOKEN labeltok, TOKEN tok, TOKEN statement)
{
  int user = labeltok->intval;
  int internal = labelmapping(user);
  if (internal < 0) internal = user; 
  
  tok->tokentype = OPERATOR;
  tok->whichval = LABELOP;
  tok->operands = makeintc(internal);
  TOKEN seq = cons(tok, cons(statement, NULL));
  return makeprogn(makeop(PROGNOP), seq);
}

/**
 * Create a label token with a unique label number operand
 */
TOKEN makelabel() 
{
    TOKEN tok = makeop(LABELOP);

    TOKEN numtok = makeintc(labelnumber);
    tok->operands = numtok;
    labelnumber++;
    
    if (DEBUG & DB_LABGOTO) {
        printf("makelabel\n");
        dbugprinttok(tok);
    }
    return tok;
}

/**
 * Create a PROGN operator token with a list of statements as operands
 */
TOKEN makeprogn(TOKEN tok, TOKEN statements)
  {  tok->tokentype = OPERATOR;
     tok->whichval = PROGNOP;
     tok->operands = statements;
     if (DEBUG & DB_MAKEPROGN)
       { printf("makeprogn\n");
         dbugprinttok(tok);
         dbugprinttok(statements);
       };
     return tok;
   }

/* look up identifier in symbol table */
TOKEN findid(TOKEN tok) 
  { SYMBOL sym = searchst(tok->stringval);
    tok->symentry = sym;
    if (sym != NULL) {
      if (sym->datatype == NULL && (DEBUG & DB_FINDID)) {
        printf("findid: sym '%s' has NULL datatype (kind=%d)\n", sym->namestring, sym->kind);
      }
      if (sym->kind == BASICTYPE) {
        tok->symtype = sym;
        tok->basicdt = sym->basicdt;
      } else if (sym->kind == CONSTSYM) {
        tok->symtype = NULL;
        tok->basicdt = sym->basicdt;
        switch (sym->basicdt) {
            case INTEGER: 
                tok->tokentype = NUMBERTOK;
                tok->intval = sym->constval.intnum; 
                break;
            case REAL: 
                tok->tokentype = NUMBERTOK;
                tok->realval = sym->constval.realnum; 
                break;
            case STRING: 
                tok->tokentype = STRINGTOK;
                strcpy(tok->stringval, sym->constval.stringconst); 
                break;
            default: 
                break;
        }
      } else {
        tok->symtype = sym->datatype;
        if (sym->datatype != NULL) tok->basicdt = sym->datatype->basicdt;
      }
    }
    if(DEBUG & DB_FINDID) dbugprinttok(tok);
    return tok; 
  }

/* install variables in symbol table */
void instvars(TOKEN idlist, TOKEN typetok)
  { SYMBOL sym, typesym; int align;
    typesym = typetok->symtype;
    if (typesym == NULL) {
        printf("ERROR: typesym is NULL!\n");
        return;
    }
    
    if (DEBUG & DB_INSTVARS) {
      printf("instvars: typetok->stringval = '%s'\n", typetok->stringval);
      if (typesym) printf("instvars: typesym ptr=%p namestring='%s' kind=%d\n", (void*)typesym, typesym->namestring, typesym->kind);
    }
    align = alignsize(typesym);
    
    idlist = revtok(idlist); /* reverse idlist to get declared order */
    while ( idlist != NULL ) /* for each id */
      { sym = searchins(idlist->stringval);
        if (DEBUG & DB_INSTVARS) printf("instvars: inserted sym ptr=%p name='%s'\n", (void*)sym, sym->namestring);
        sym->kind = VARSYM;
        sym->offset = wordaddress(blockoffs[blocknumber], align); /* "next" */
        sym->size = typesym->size;
        blockoffs[blocknumber] = sym->offset + sym->size; /* "next" */
        sym->datatype = typesym;
        sym->basicdt = typesym->basicdt;
        idlist = idlist->link;
      };

    if (DEBUG & DB_INSTVARS) {
        printf("instvars: typetok->stringval = '%s'\n", typetok->stringval);
        printf("instvars: typesym->namestring = '%s'\n", typesym->namestring);
        printf("instvars: align = %d\n", align);
        printstlevel(blocknumber);
    }
  }

/* install constant in symbol table */
void instconst(TOKEN idtok, TOKEN consttok)
  { SYMBOL sym;
    if (DEBUG & DB_INSTCONST) {
     printf("instconst\n");
     dbugprinttok(idtok);
     dbugprinttok(consttok);
  }

    sym = searchins(idtok->stringval);
    sym->kind = CONSTSYM;
    sym->basicdt = consttok->basicdt;
    switch (consttok->basicdt) {
        case INTEGER: 
            sym->constval.intnum = consttok->intval;
            if (DEBUG & DB_INSTCONST) printf("instconst: intnum = '%d'\n", sym->constval.intnum);
            break;
        case REAL: 
            sym->constval.realnum = consttok->realval; 
            if (DEBUG & DB_INSTCONST) printf("instconst: realnum = '%f'\n", sym->constval.realnum);
            break;
        case STRING: 
            strcpy(sym->constval.stringconst, consttok->stringval); 
            if (DEBUG & DB_INSTCONST) printf("instconst: stringconst = '%s'\n", sym->constval.stringconst);
            break;
        default: 
            break;
    }
  }

/* instlabel installs a user label into the label table */
void  instlabel (TOKEN num)
  { int label = num->intval;
    if (label < 0) {
        fprintf(stderr, "Error: Negative label number %d\n", label);
        return;
    }
    labelmap[labelnumber] = label;
    labelnumber++;
  }

/* insttype will install a type name in symbol table.
   typetok is a token containing symbol table pointers. */
void  insttype(TOKEN typename, TOKEN typetok)
  { SYMBOL sym, typesym;
    typesym = typetok->symtype;
    if (typesym == NULL) {
        printf("ERROR: typesym is NULL!\n");
        return;
    }
    sym = searchins(typename->stringval);
    sym->kind = TYPESYM;
    sym->size = typesym->size;
    sym->basicdt = typesym->basicdt;
    sym->offset = 0;
    sym->datatype = typesym;
  }

/* instfields will install type in a list idlist of field name tokens:
   re, im: real    put the pointer to REAL in the RE, IM tokens.
   typetok is a token whose symtype is a symbol table pointer.
   Note that nconc() can be used to combine these lists after instrec() */
TOKEN instfields(TOKEN idlist, TOKEN typetok)
  { SYMBOL typesym;
    typesym = typetok->symtype;
    if (typesym == NULL) {
        printf("ERROR: typesym is NULL!\n");
        return NULL;
    }
    /* idlist is reverse order bc of the parser.
       reverse it so fields are in declared order. */
    TOKEN head = revtok(idlist);
    TOKEN p = head;
    while ( p != NULL ) {
      p->symtype = typesym;
      p->basicdt = typesym->basicdt;
      p = p->link;
    };
    return head;
  }

/* makesubrange makes a SUBRANGE symbol table entry, puts the pointer to it
   into tok, and returns tok. */
TOKEN makesubrange(TOKEN tok, int low, int high)
  { SYMBOL sym;
    sym = symalloc();
    sym->kind = SUBRANGE;
    sym->basicdt = INTEGER;
    sym->size = basicsizes[INTEGER];
    sym->offset = 0;
    sym->lowbound = low;
    sym->highbound = high;
    tok->symtype = sym;
    tok->basicdt = INTEGER;
    return tok;
  }

/* instenum installs an enumerated subrange in the symbol table,
   e.g., type color = (red, white, blue)
   by calling makesubrange and returning the token it returns. */
TOKEN instenum(TOKEN idlist)
  { 
    /* idlist in reverse order; rev it so enums installed in declared order */
    TOKEN rev = revtok(idlist);
    int val = 0;
    SYMBOL sub = symalloc();
    sub->kind = SUBRANGE;
    sub->basicdt = INTEGER;
    sub->size = basicsizes[INTEGER];
    sub->offset = 0;
    sub->lowbound = 0;

    /* install enums and assign incr vals */
    TOKEN l = rev;
    while ( l != NULL ) { 
      SYMBOL sym = searchins(l->stringval);
      sym->kind = CONSTSYM;
      sym->basicdt = INTEGER;
      sym->constval.intnum = val;
      
      sym->datatype = sub;
      val = val + 1;
      l = l->link;
    };

    sub->lowbound = 0;
    sub->highbound = val - 1;

    TOKEN tok = talloc();
    tok->symtype = sub;
    tok->basicdt = INTEGER;
    return tok;
  }

/* instdotdot installs a .. subrange in the symbol table.
   dottok is a (now) unused token that is recycled. */
TOKEN instdotdot(TOKEN lowtok, TOKEN dottok, TOKEN hightok)
  { int low, high;
    low = (lowtok->basicdt == INTEGER) ? lowtok->intval : (int) lowtok->realval;
    high = (hightok->basicdt == INTEGER) ? hightok->intval : (int) hightok->realval;
    return makesubrange(dottok, low, high);
  }

/* findtype looks up a type name in the symbol table, puts the pointer
   to its type into tok->symtype, returns tok. */
TOKEN findtype(TOKEN tok)
  { SYMBOL sym;
    sym = searchst(tok->stringval);
    if (sym != NULL)
      { tok->symtype = sym;
        tok->basicdt = sym->basicdt;
      };
    return tok;
  }

/* settoktype sets up the type fields of token tok.
   typ = type pointer, ent = symbol table entry of the variable  */
void  settoktype(TOKEN tok, SYMBOL typ, SYMBOL ent)
  { tok->symtype = typ;
    if (typ != NULL) tok->basicdt = typ->basicdt;
    tok->symentry = ent;
  }

/* instarray installs an array declaration into the symbol table.
   bounds points to a SUBRANGE symbol table entry.
   The symbol table pointer is returned in token typetok. */
TOKEN instarray(TOKEN bounds, TOKEN typetok)
  { SYMBOL sym, typesym, bnd;
    bnd = bounds->symtype;
    if (bnd->kind == TYPESYM && bnd->datatype) {
        bounds->symtype = bnd->datatype;
    }

    /* printf("%d\n",bounds->symtype->kind); */
    assert(bounds->symtype->kind == SUBRANGE );

    typesym = typetok->symtype;

    if (typesym == NULL) {
        printf("ERROR: typesym is NULL!\n");
        return NULL;
    }

    int low = bounds->symtype->lowbound;
    int high = bounds->symtype->highbound;
    sym = symalloc();
    sym->kind = ARRAYSYM;
    sym->basicdt = typesym->basicdt;
    sym->datatype = typesym;
    sym->lowbound = low;
    sym->highbound = high;
    sym->size = (high - low + 1) * typesym->size;
    sym->offset = 0;

    typetok->tokentype = IDENTIFIERTOK;
    typetok->symtype = sym;
    typetok->basicdt = ARRAY;

    return typetok;
  }

/* instpoint will install a pointer type in symbol table */
TOKEN instpoint(TOKEN tok, TOKEN typename)
  { SYMBOL sym, typesym;
    typesym = searchins(typename->stringval);
    if (typesym == NULL) {
        printf("ERROR: typesym is NULL!\n");
        return NULL;
    }
    sym = symalloc();
    sym->kind = POINTERSYM;
    sym->basicdt = POINTER;
    sym->datatype = typesym;
    sym->size = basicsizes[POINTER];
    sym->offset = 0;
    tok->tokentype = IDENTIFIERTOK;
    tok->symtype = sym;
    return tok;
  }

/* instrec will install a record definition.  Each token in the linked list
   argstok has a pointer its type.  rectok is just a trash token to be
   used to return the result in its symtype */
TOKEN instrec(TOKEN rectok, TOKEN argstok)
  { SYMBOL sym, argtypesym, argsym;
    int offset = 0, align = 1;
    sym = symalloc();
    sym->kind = RECORDSYM;
    sym->basicdt = RECORD;
    sym->size = 0;

    /* create field syms. compute offsets and copy into the local syms. */
    SYMBOL fieldlist = NULL;
    TOKEN p = argstok;
    SYMBOL tail = NULL;

    while (p != NULL) {
      SYMBOL argtype = p->symtype;
      if (argtype == NULL) {
        printf("ERROR: argtype is NULL for field '%s'!\n", p->stringval);
        p = p->link;
        continue;
      }
      offset = wordaddress(offset, alignsize(argtype));

      SYMBOL nf = makesym(p->stringval);
      nf->kind = TYPESYM; 
      nf->offset = offset;
      nf->datatype = argtype;
      nf->basicdt = argtype->basicdt;
      nf->size = argtype->size;
      nf->link = NULL;
      if (fieldlist == NULL) {
        fieldlist = nf;
        tail = nf;
      } else {
        tail->link = nf;
        tail = nf;
      }
      
      offset += argtype->size;
      if (alignsize(argtype) > align) align = alignsize(argtype);

      p = p->link;
    }

    sym->size = wordaddress(offset, align);
    sym->offset = 0;
    
    sym->datatype = fieldlist; /* attach the copied field list to the record */

    rectok->tokentype = IDENTIFIERTOK;
    rectok->symtype = sym;
    rectok->basicdt = RECORD;
    return rectok;
  }

/* Helper to fold const int offset expressions; returns 1 on success 
   Added bc lack of folding caused issues in codegen */
static int constoffset(TOKEN t, int *val) {
  if (!t || !val) return 0;
  if (t->tokentype == NUMBERTOK) {
    *val = t->intval;
    return 1;
  }
  if (t->tokentype == OPERATOR && (t->whichval == PLUSOP || t->whichval == MINUSOP)) {
    TOKEN l = t->operands;
    TOKEN r = l ? l->link : NULL;
    int lv, rv;
    if (l && r && constoffset(l, &lv) && constoffset(r, &rv)) {
      *val = (t->whichval == PLUSOP) ? lv + rv : lv - rv;
      return 1;
    }
  }
  return 0;
}

/* makearef makes an array reference operation.
   off is be an integer constant token
   tok (if not NULL) is a (now) unused token that is recycled. */
TOKEN makearef(TOKEN var, TOKEN off, TOKEN tok)
  { SYMBOL arefsym, typesym;
    arefsym = var->symtype;
    if (arefsym == NULL) {
        printf("ERROR: arefsym is NULL!\n");
        return NULL;
    }
    typesym = arefsym->datatype;
    if (typesym == NULL) {
        printf("ERROR: typesym is NULL!\n");
        return NULL;
    }

    /* fold const offset */
    int offval;
    if (constoffset(off, &offval)) {
      off = makeintc(offval);
    }
    
    if (tok == NULL) tok = makeop(AREFOP);

    tok->tokentype = OPERATOR;
    tok->whichval = AREFOP;
    tok->operands = var;
    var->link = off;
    off->link = NULL;
    tok->basicdt = typesym->basicdt;
    tok->symtype = typesym;
    return tok;
  }

/* makefloat forces the item tok to be floating, by floating a constant
   or by inserting a FLOATOP operator */
TOKEN makefloat(TOKEN tok)
  { if (tok->basicdt == INTEGER)
      {
        /* if tok is an int const, convert it to real const */
        if (tok->tokentype == NUMBERTOK) {
            tok->basicdt = REAL;
            tok->realval = (double) tok->intval;
            tok->link = NULL;
            return tok;
        } else {
            /* non-constant */
            TOKEN floatop = makeop(FLOATOP);
            floatop->operands = tok;
            tok->link = NULL;
            return floatop;
        }
      }
    else return tok;
  }

/* arrayref processes an array reference a[i]
   subs is a list of subscript expressions.
   tok and tokb are (now) unused tokens that are recycled. */
TOKEN arrayref(TOKEN arr, TOKEN tok, TOKEN subs, TOKEN tokb)
  { SYMBOL arefsym, typesym;
    TOKEN off, sub;
    int low, size;
    assert( arr->symtype->kind == ARRAYSYM );
    arefsym = arr->symtype;
    if (arefsym == NULL) {
        printf("ERROR: arefsym is NULL!\n");
        return NULL;
    }
    typesym = arefsym->datatype;
    if (typesym == NULL) {
        printf("ERROR: typesym is NULL!\n");
        return NULL;
    }

    off = makeintc(0);
    sub = subs;
    while ( sub != NULL ) { /* for each subscript */
      low = arefsym->lowbound;
      size = typesym->size;
      /* copy the sub token to not break subs */
      TOKEN subc = copytok(sub);
      /* if sub and offset are const, compute a const offset
         so aref offset is a number and not an expr. */
      if (subc->tokentype == NUMBERTOK && off->tokentype == NUMBERTOK) {
        off->intval += (subc->intval - low) * size;
      } else if (off->tokentype == NUMBERTOK && off->intval == 0 && 
                  subc->tokentype == IDENTIFIERTOK) {
        TOKEN sz = makeintc(size);
        TOKEN mult = binop(makeop(TIMESOP), sz, subc); /* (* size i) */
        TOKEN base = makeintc(-low * size);
        off = makeplus(base, mult, makeop(PLUSOP));
      } else {
        /* off = off + (sub - low) * size */
        off = addoffs(off, mulint(makeplus(subc,
                      makeintc(-low), makeop(PLUSOP)), size));
      }
      arefsym = typesym;
      if (arefsym != NULL) typesym = arefsym->datatype;
      sub = sub->link;
    };

    /* fold const offset */
    int offval;
    if (constoffset(off, &offval)) {
      off = makeintc(offval);
    }

    return makearef(arr, off, tok);
  }

/* reducedot handles a record reference.
   dot is a (now) unused token that is recycled. */
TOKEN reducedot(TOKEN var, TOKEN dot, TOKEN field)
  {
    SYMBOL rec = NULL;
    if (var && var->symtype) {
        rec = var->symtype->datatype;
    }
    if (rec == NULL) {
      /* no record type: return DOT */
      dot->operands = var; 
      var->link = field; 
      field->link = NULL; 
      dot->symtype = var ? var->symtype : NULL; 
      dot->basicdt = var ? var->basicdt : 0; 
      return dot;
    }

    /* find the field in the record's list */
    SYMBOL f = rec->datatype;
    while (f != NULL && strcmp(f->namestring, field->stringval) != 0) f = f->link;
    if (f == NULL) {
      /* field not found: return DOT */
      dot->operands = var; 
      var->link = field; 
      field->link = NULL; 
      dot->symtype = var ? var->symtype : NULL; 
      dot->basicdt = var ? var->basicdt : 0; 
      return dot;
    }

    int off = f->offset;

    /* If var is an AREF, add field offset */
    if (var->tokentype == OPERATOR && var->whichval == AREFOP && var->operands && var->operands->link) {
      TOKEN offTok = var->operands->link;
      TOKEN add = addint(offTok, makeintc(off), makeop(PLUSOP));
      /* fold const offset */
      int folded;
      if (constoffset(add, &folded)) add = makeintc(folded);
      var->operands->link = add;
      var->symtype = f->datatype; 
      var->basicdt = f->datatype->basicdt;
      return var;
    }

    /* If var is DOT, fold into AREF */
    if (var->tokentype == OPERATOR && var->whichval == DOTOP && var->operands
        && var->operands->tokentype == OPERATOR && var->operands->whichval == AREFOP) {
      TOKEN arefnode = var->operands;
      if (arefnode->operands && arefnode->operands->link) {
        TOKEN offTok = arefnode->operands->link;
        TOKEN add = addint(offTok, makeintc(off), makeop(PLUSOP));
        /* fold const offset */
        int folded;
        if (constoffset(add, &folded)) add = makeintc(folded);
        arefnode->operands->link = add;
        arefnode->symtype = f->datatype; 
        arefnode->basicdt = f->datatype->basicdt;
        return arefnode;
      }
    }

    /* Otherwise create a new AREF */
    TOKEN base = var;
    if (var->tokentype == OPERATOR && var->whichval == DOTOP && var->operands) base = var->operands;
    TOKEN aref = makearef(base, makeintc(off), makeop(AREFOP));
    aref->symtype = f->datatype; 
    aref->basicdt = f->datatype->basicdt;
    return aref;
  }

/* dopoint handles a ^ operator.  john^ becomes (^ john) with type record
   tok is a (now) unused token that is recycled. */
TOKEN dopoint(TOKEN var, TOKEN tok)
  { SYMBOL pointsym, typesym;
    if (var && var->symtype) {
      SYMBOL s = var->symtype;
      if (s->kind == TYPESYM && s->datatype && s->datatype->kind == POINTERSYM) {
        SYMBOL ptr = s->datatype;
        
        if (ptr->datatype == NULL) ptr->datatype = s;
        var->symtype = ptr;
      } 
    }
    if (DEBUG & DB_DOPOINT) printf("  symtype: %d datatype: %d\n", var->symtype->kind, var->symtype->datatype->kind);

    assert( var->symtype->kind == POINTERSYM );
    assert( var->symtype->datatype->kind == TYPESYM );
    pointsym = var->symtype;
    
    if (pointsym == NULL) {
        printf("ERROR: pointsym is NULL!\n");
        return NULL;
    }
    typesym = pointsym->datatype;
    if (typesym == NULL) {
        printf("ERROR: typesym is NULL!\n");
        return NULL;
    }
    if (tok == NULL) tok = makeop(POINTEROP);
    tok->tokentype = OPERATOR;
    tok->whichval = POINTEROP;
    tok->operands = var;
    var->link = NULL;
    tok->basicdt = typesym->basicdt;
    tok->symtype = typesym;
    return tok;
  }

/* makefix forces the item tok to be integer, by truncating a constant
   or by inserting a FIXOP operator */
TOKEN makefix(TOKEN tok)
  { if (tok->basicdt == REAL)
      {
        /* if tok is an int const, convert it to real const */
        if (tok->tokentype == NUMBERTOK) {
            tok->basicdt = INTEGER;
            tok->intval = (int) tok->realval;
            tok->link = NULL;
            return tok;
        } else {
            TOKEN fixop = makeop(FIXOP);
            fixop->operands = tok;
            tok->link = NULL;
            return fixop;
        }
      }
    else return tok;
  }

/* makeprogram makes the tree structures for the top-level program */
TOKEN makeprogram(TOKEN name, TOKEN args, TOKEN statements)
  {
    TOKEN prog = makeop(PROGRAMOP);

    prog->operands = name;

    TOKEN idprogn = makeprogn(makeop(PROGNOP), args);

    name->link = idprogn;
    idprogn->link = statements;

    return prog;
  }

int wordaddress(int n, int wordsize)
  { return ((n + wordsize - 1) / wordsize) * wordsize; }
 
void yyerror (char const *s)
{
  fprintf (stderr, "%s\n", s);
}

int main(void)          /*  */
  { int res;
    initsyms();
    res = yyparse();
    printstlevel(1);    /* to see level 0 too, change to:   printst();  */
    printf("yyparse result = %8d\n", res);
    if (DEBUG & DB_PARSERES) dbugprinttok(parseresult);
    ppexpr(parseresult);           /* Pretty-print the result tree */
    /* uncomment following to call code generator. */
     
    gencode(parseresult, blockoffs[blocknumber], labelnumber);

  }
