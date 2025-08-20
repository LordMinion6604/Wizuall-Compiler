/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison implementation for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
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
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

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

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output, and Bison version.  */
#define YYBISON 30802

/* Bison version string.  */
#define YYBISON_VERSION "3.8.2"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1




/* First part of user prologue.  */
#line 2 "parser.y"

#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <error.h>
#include <errno.h>

#include "helper.h"
#include "parser.tab.h"

void yyerror(char *s)
{
fprintf(stderr,"%s\n",s);
return;
}

int yywrap()
{
    return 1;
}

#define printob printf("[")
#define printcb printf("]")
#define println printf("\n")
#define printlist(l) PrintList(l); println

void PrintList(list *l) {
    if(l) {
        if(l->first) {
            printob;
            PrintList(l->first);
            PrintList(l->rest);
            printcb;
        }
        else printf("%g ",l->value);
    }
}

int nodecount = 0;
list *NewNode(void) {
    list *temp = (list*)malloc(sizeof(list));
    if(temp) {
        nodecount++;
        temp->first = NULL;
        temp->rest = NULL;
        temp->value = 0;
    }
    else error(-1,errno,"Allocation failed at %dth new node.", nodecount+1);
    return temp;
}

void FreeRecursive(list *l) {
    if(l) {
        FreeRecursive(l->first);
        FreeRecursive(l->rest);
        free(l);
        nodecount--;
    }
}

void AddAtomToList(double num, list *l) {
    if(l) {
        if(l->first) {
            AddAtomToList(num, l->first);
            AddAtomToList(num, l->rest);
        }
        else l->value += num;
    }
}

list *Add(list *one, list *two) {
    if(!(one || two)) return NULL;
    if(one && !two) return one;
    if(!one && two) return two;
    if(one->first) {
        if(two->first) {
            one->first = Add(one->first, two->first);
            one->rest = Add(one->rest, two->rest);
            return one;
        }
        else {
            AddAtomToList(two->value, one->first);
            free(two);
            return one;
        }
    }
    else {
        AddAtomToList(one->value, two);
        free(one);
        return two;
    }
}

void MultiplyAtomToList(double num, list *l) {
    if(l) {
        if(l->first) {
            MultiplyAtomToList(num, l->first);
            MultiplyAtomToList(num, l->rest);
        }
        else l->value *= num;
    }
}

list *Multiply(list *one, list *two) {
    if(!(one || two)) return NULL;
    if(one && !two) return one;
    if(!one && two) return two;
    if(one->first) {
        if(two->first) {
            one->first = Multiply(one->first, two->first);
            one->rest = Multiply(one->rest, two->rest);
            return one;
        }
        else {
            MultiplyAtomToList(two->value, one->first);
            free(two);
            return one;
        }
    }
    else {
        MultiplyAtomToList(one->value, two);
        free(one);
        return two;
    }
}

list *lst; /* for debugging. temp. */

list *CloneList(list *src)
{
    if(!src) return NULL;
    list *new = NewNode();
    new->value = src->value;
    if(src->name) new->name = strdup(src->name);
    new->first = CloneList(src->first);
    new->rest = CloneList(src->rest);
    return new;
}

Symbol *symbol_table = NULL;

void PrintAssignment(char* name, list* val)
{
    PrintList(val);
    printf(" assigned to %s .\n",name);
}

void add_symbol(char *name, list *val)
{
    Symbol *s;
    for(s = symbol_table; s; s = s->next)
    {
        if(strcmp(s->name, name) == 0)
        {
            s->value = CloneList(val);
            return;
        }
    }
    s = malloc(sizeof(Symbol));
    s->name = strdup(name);
    s->value = CloneList(val);
    s->next = symbol_table;
    symbol_table = s;
}

int executing = 1;

int Bolexpr(const char* op, int left, int right) {
	if (strcmp(op, "<") == 0) {
		return left < right;
	} else if (strcmp(op, "<=") == 0) {
		return left <= right;
	} else if (strcmp(op, ">") == 0) {
		return left > right;
	} else if (strcmp(op, ">=") == 0) {
		return left >= right;
	} else if (strcmp(op, "==") == 0) {
		return left == right;
	} else if (strcmp(op, "!=") == 0) {
		return left != right;
	}
	return 0; // Default case
}

list *lookup_symbol(char *name)
{
    Symbol *s;
    for(s = symbol_table; s; s = s->next)
    {
        if(strcmp(s->name, name) == 0)
        {
            return CloneList(s->value);
        }
    }
    yyerror("Undefined variable");
    return NewNode();
}


#line 272 "parser.tab.c"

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

#include "parser.tab.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_IF = 3,                         /* IF  */
  YYSYMBOL_ELSE = 4,                       /* ELSE  */
  YYSYMBOL_RETURN = 5,                     /* RETURN  */
  YYSYMBOL_WHILE = 6,                      /* WHILE  */
  YYSYMBOL_VAR = 7,                        /* VAR  */
  YYSYMBOL_NUM = 8,                        /* NUM  */
  YYSYMBOL_LOAD = 9,                       /* LOAD  */
  YYSYMBOL_PLOT = 10,                      /* PLOT  */
  YYSYMBOL_BAR = 11,                       /* BAR  */
  YYSYMBOL_AVGALL = 12,                    /* AVGALL  */
  YYSYMBOL_MINALL = 13,                    /* MINALL  */
  YYSYMBOL_MAXALL = 14,                    /* MAXALL  */
  YYSYMBOL_MEDIANALL = 15,                 /* MEDIANALL  */
  YYSYMBOL_FILENAME = 16,                  /* FILENAME  */
  YYSYMBOL_FREQUENCY = 17,                 /* FREQUENCY  */
  YYSYMBOL_HEATMAP = 18,                   /* HEATMAP  */
  YYSYMBOL_SCATTERPLOT = 19,               /* SCATTERPLOT  */
  YYSYMBOL_CLUSTER = 20,                   /* CLUSTER  */
  YYSYMBOL_SLICEROW = 21,                  /* SLICEROW  */
  YYSYMBOL_SLICECOL = 22,                  /* SLICECOL  */
  YYSYMBOL_23_n_ = 23,                     /* '\n'  */
  YYSYMBOL_24_ = 24,                       /* '='  */
  YYSYMBOL_25_ = 25,                       /* '('  */
  YYSYMBOL_26_ = 26,                       /* ')'  */
  YYSYMBOL_27_ = 27,                       /* '{'  */
  YYSYMBOL_28_ = 28,                       /* '}'  */
  YYSYMBOL_29_ = 29,                       /* '<'  */
  YYSYMBOL_30_ = 30,                       /* '>'  */
  YYSYMBOL_31_ = 31,                       /* '!'  */
  YYSYMBOL_32_ = 32,                       /* '+'  */
  YYSYMBOL_33_ = 33,                       /* '*'  */
  YYSYMBOL_34_ = 34,                       /* '['  */
  YYSYMBOL_35_ = 35,                       /* ']'  */
  YYSYMBOL_YYACCEPT = 36,                  /* $accept  */
  YYSYMBOL_LINES = 37,                     /* LINES  */
  YYSYMBOL_STATEMENT = 38,                 /* STATEMENT  */
  YYSYMBOL_LINE = 39,                      /* LINE  */
  YYSYMBOL_CONDITIONAL = 40,               /* CONDITIONAL  */
  YYSYMBOL_41_1 = 41,                      /* $@1  */
  YYSYMBOL_THENBLOCK = 42,                 /* THENBLOCK  */
  YYSYMBOL_ELSEBLOCK = 43,                 /* ELSEBLOCK  */
  YYSYMBOL_LOOP = 44,                      /* LOOP  */
  YYSYMBOL_BOLEXPR = 45,                   /* BOLEXPR  */
  YYSYMBOL_EXPR = 46,                      /* EXPR  */
  YYSYMBOL_TERM = 47,                      /* TERM  */
  YYSYMBOL_FACTOR = 48,                    /* FACTOR  */
  YYSYMBOL_LIST = 49,                      /* LIST  */
  YYSYMBOL_EXTEND = 50,                    /* EXTEND  */
  YYSYMBOL_VIZUAL = 51                     /* VIZUAL  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;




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

/* Work around bug in HP-UX 11.23, which defines these macros
   incorrectly for preprocessor constants.  This workaround can likely
   be removed in 2023, as HPE has promised support for HP-UX 11.23
   (aka HP-UX 11i v2) only through the end of 2022; see Table 2 of
   <https://h20195.www2.hpe.com/V2/getpdf.aspx/4AA4-7673ENW.pdf>.  */
#ifdef __hpux
# undef UINT_LEAST8_MAX
# undef UINT_LEAST16_MAX
# define UINT_LEAST8_MAX 255
# define UINT_LEAST16_MAX 65535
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
typedef yytype_int8 yy_state_t;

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
# define YY_USE(E) ((void) (E))
#else
# define YY_USE(E) /* empty */
#endif

/* Suppress an incorrect diagnostic about yylval being uninitialized.  */
#if defined __GNUC__ && ! defined __ICC && 406 <= __GNUC__ * 100 + __GNUC_MINOR__
# if __GNUC__ * 100 + __GNUC_MINOR__ < 407
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")
# else
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")              \
    _Pragma ("GCC diagnostic ignored \"-Wmaybe-uninitialized\"")
# endif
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

#if !defined yyoverflow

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
#endif /* !defined yyoverflow */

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
#define YYFINAL  2
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   150

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  36
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  16
/* YYNRULES -- Number of rules.  */
#define YYNRULES  42
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  93

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   277


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX)                                \
  (0 <= (YYX) && (YYX) <= YYMAXUTOK                     \
   ? YY_CAST (yysymbol_kind_t, yytranslate[YYX])        \
   : YYSYMBOL_YYUNDEF)

/* YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex.  */
static const yytype_int8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
      23,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    31,     2,     2,     2,     2,     2,     2,
      25,    26,    33,    32,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
      29,    24,    30,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,    34,     2,    35,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    27,     2,    28,     2,     2,     2,     2,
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
      15,    16,    17,    18,    19,    20,    21,    22
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,   225,   225,   226,   229,   230,   231,   232,   235,   236,
     237,   241,   241,   244,   247,   251,   254,   255,   256,   257,
     258,   259,   262,   263,   265,   266,   268,   269,   270,   271,
     273,   274,   275,   277,   278,   284,   292,   309,   320,   338,
     353,   386,   403
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if YYDEBUG || 0
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "\"end of file\"", "error", "\"invalid token\"", "IF", "ELSE", "RETURN",
  "WHILE", "VAR", "NUM", "LOAD", "PLOT", "BAR", "AVGALL", "MINALL",
  "MAXALL", "MEDIANALL", "FILENAME", "FREQUENCY", "HEATMAP", "SCATTERPLOT",
  "CLUSTER", "SLICEROW", "SLICECOL", "'\\n'", "'='", "'('", "')'", "'{'",
  "'}'", "'<'", "'>'", "'!'", "'+'", "'*'", "'['", "']'", "$accept",
  "LINES", "STATEMENT", "LINE", "CONDITIONAL", "$@1", "THENBLOCK",
  "ELSEBLOCK", "LOOP", "BOLEXPR", "EXPR", "TERM", "FACTOR", "LIST",
  "EXTEND", "VIZUAL", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-38)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int8 yypact[] =
{
     -38,    15,   -38,   -17,     2,    21,   -38,    30,    35,    16,
      17,    22,   -38,     9,    -3,   -38,   -38,   -38,   -38,    12,
      26,   -38,   -38,     9,     9,     9,   -38,   -38,   -38,   -38,
      50,   -38,    63,    64,   -38,   -19,    -3,    -3,    -3,    38,
     -38,     9,     9,    48,    46,    56,    18,    70,    52,    53,
     -38,   -38,   -38,   -38,    54,   -38,    26,   -38,   -38,   -15,
       9,    -5,    61,    72,   -38,    76,   -38,   -38,    -3,    73,
       9,     9,    69,     9,    69,     9,   -38,   -38,   -38,   -38,
     -38,    69,    69,    69,    69,    58,    87,   -38,    75,   -38,
     -38,   116,   -38
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       3,     0,     1,     0,     0,    28,    27,     0,     0,     0,
       0,     0,    10,     0,     0,     2,     5,     4,     6,     0,
      23,    25,     7,     0,     0,     0,    35,    38,    39,    40,
       0,    37,     0,     0,    28,     0,    34,    34,     0,     0,
       8,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      26,    33,    31,    30,     0,    29,    22,    24,    11,     0,
       0,     0,     0,     0,     9,     0,    41,    42,    34,     0,
       0,     0,    16,     0,    18,     0,     3,    36,    32,     3,
      12,    20,    17,    19,    21,     0,     0,    15,     0,     3,
      13,     0,    14
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
     -38,   -37,   -38,   -38,   -38,   -38,   -38,   -38,   -38,    79,
     -13,    65,    62,    -8,   -36,   -38
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int8 yydefgoto[] =
{
       0,     1,    15,    16,    17,    69,    80,    90,    18,    43,
      19,    20,    21,    51,    52,    22
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int8 yytable[] =
{
      35,    53,    34,     6,    36,    37,    39,    50,    23,    70,
      44,    44,    46,    41,    71,     2,    34,     6,     3,    73,
      13,     4,     5,     6,     7,     8,     9,    24,    30,    14,
      54,    38,    78,    31,    13,    40,    10,    11,    12,    85,
      13,    64,    86,    14,    41,    25,    26,    72,    74,    14,
      41,    32,    91,    27,    28,    29,    33,    81,    82,    42,
      83,     3,    84,    47,     4,     5,     6,     7,     8,     9,
      59,    48,    49,    55,    58,    60,    61,    62,    41,    10,
      11,    12,    63,    13,    65,    75,    87,    66,    67,    68,
       3,    77,    14,     4,     5,     6,     7,     8,     9,    76,
      79,    41,    89,    45,    57,     0,    56,     0,    10,    11,
      12,     0,    13,     0,     0,    88,     0,     0,     0,     3,
       0,    14,     4,     5,     6,     7,     8,     9,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    10,    11,    12,
       0,    13,     0,     0,    92,     0,     0,     0,     0,     0,
      14
};

static const yytype_int8 yycheck[] =
{
      13,    37,     7,     8,     7,     8,    14,    26,    25,    24,
      23,    24,    25,    32,    29,     0,     7,     8,     3,    24,
      25,     6,     7,     8,     9,    10,    11,    25,    12,    34,
      38,    34,    68,    17,    25,    23,    21,    22,    23,    76,
      25,    23,    79,    34,    32,    24,    16,    60,    61,    34,
      32,    34,    89,    18,    19,    20,    34,    70,    71,    33,
      73,     3,    75,    13,     6,     7,     8,     9,    10,    11,
      24,     8,     8,    35,    26,    29,    30,    31,    32,    21,
      22,    23,    26,    25,    14,    24,    28,    35,    35,    35,
       3,    15,    34,     6,     7,     8,     9,    10,    11,    27,
      27,    32,    27,    24,    42,    -1,    41,    -1,    21,    22,
      23,    -1,    25,    -1,    -1,    28,    -1,    -1,    -1,     3,
      -1,    34,     6,     7,     8,     9,    10,    11,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    21,    22,    23,
      -1,    25,    -1,    -1,    28,    -1,    -1,    -1,    -1,    -1,
      34
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,    37,     0,     3,     6,     7,     8,     9,    10,    11,
      21,    22,    23,    25,    34,    38,    39,    40,    44,    46,
      47,    48,    51,    25,    25,    24,    16,    18,    19,    20,
      12,    17,    34,    34,     7,    46,     7,     8,    34,    49,
      23,    32,    33,    45,    46,    45,    46,    13,     8,     8,
      26,    49,    50,    50,    49,    35,    47,    48,    26,    24,
      29,    30,    31,    26,    23,    14,    35,    35,    35,    41,
      24,    29,    46,    24,    46,    24,    27,    15,    50,    27,
      42,    46,    46,    46,    46,    37,    37,    28,    28,    27,
      43,    37,    28
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    36,    37,    37,    38,    38,    38,    38,    39,    39,
      39,    41,    40,    42,    43,    44,    45,    45,    45,    45,
      45,    45,    46,    46,    47,    47,    48,    48,    48,    48,
      49,    49,    49,    50,    50,    51,    51,    51,    51,    51,
      51,    51,    51
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     2,     0,     1,     1,     1,     1,     2,     4,
       1,     0,     6,     4,     3,     7,     3,     4,     3,     4,
       4,     4,     3,     1,     3,     1,     3,     1,     1,     3,
       2,     2,     4,     1,     0,     2,     5,     2,     2,     2,
       2,     4,     4
};


enum { YYENOMEM = -2 };

#define yyerrok         (yyerrstatus = 0)
#define yyclearin       (yychar = YYEMPTY)

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYNOMEM         goto yyexhaustedlab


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

/* Backward compatibility with an undocumented macro.
   Use YYerror or YYUNDEF. */
#define YYERRCODE YYUNDEF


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




# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  if (!yyvaluep)
    return;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/*---------------------------.
| Print this symbol on YYO.  |
`---------------------------*/

static void
yy_symbol_print (FILE *yyo,
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  yy_symbol_value_print (yyo, yykind, yyvaluep);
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
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp,
                 int yyrule)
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
                       YY_ACCESSING_SYMBOL (+yyssp[yyi + 1 - yynrhs]),
                       &yyvsp[(yyi + 1) - (yynrhs)]);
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
# define YYDPRINTF(Args) ((void) 0)
# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)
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






/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep)
{
  YY_USE (yyvaluep);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/* Lookahead token kind.  */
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
    yy_state_fast_t yystate = 0;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus = 0;

    /* Refer to the stacks through separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* Their size.  */
    YYPTRDIFF_T yystacksize = YYINITDEPTH;

    /* The state stack: array, bottom, top.  */
    yy_state_t yyssa[YYINITDEPTH];
    yy_state_t *yyss = yyssa;
    yy_state_t *yyssp = yyss;

    /* The semantic value stack: array, bottom, top.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs = yyvsa;
    YYSTYPE *yyvsp = yyvs;

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;



#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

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
  YY_STACK_PRINT (yyss, yyssp);

  if (yyss + yystacksize - 1 <= yyssp)
#if !defined yyoverflow && !defined YYSTACK_RELOCATE
    YYNOMEM;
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
        YYNOMEM;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
        yystacksize = YYMAXDEPTH;

      {
        yy_state_t *yyss1 = yyss;
        union yyalloc *yyptr =
          YY_CAST (union yyalloc *,
                   YYSTACK_ALLOC (YY_CAST (YYSIZE_T, YYSTACK_BYTES (yystacksize))));
        if (! yyptr)
          YYNOMEM;
        YYSTACK_RELOCATE (yyss_alloc, yyss);
        YYSTACK_RELOCATE (yyvs_alloc, yyvs);
#  undef YYSTACK_RELOCATE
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

  /* YYCHAR is either empty, or end-of-input, or a valid lookahead.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token\n"));
      yychar = yylex ();
    }

  if (yychar <= YYEOF)
    {
      yychar = YYEOF;
      yytoken = YYSYMBOL_YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else if (yychar == YYerror)
    {
      /* The scanner already issued an error message, process directly
         to error recovery.  But do not keep the error token as
         lookahead, it is too special and may lead us to an endless
         loop in error recovery. */
      yychar = YYUNDEF;
      yytoken = YYSYMBOL_YYerror;
      goto yyerrlab1;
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
  case 8: /* LINE: EXPR '\n'  */
#line 235 "parser.y"
                                                { if(executing){printlist(yyvsp[-1]); }}
#line 1375 "parser.tab.c"
    break;

  case 9: /* LINE: VAR '=' EXPR '\n'  */
#line 236 "parser.y"
                                                { if(executing){add_symbol(yyvsp[-3]->name, yyvsp[-1]); PrintAssignment(yyvsp[-3]->name, yyvsp[-1]); }}
#line 1381 "parser.tab.c"
    break;

  case 11: /* $@1: %empty  */
#line 241 "parser.y"
                                     {printf("%d", yyvsp[-1]->value); if(yyvsp[-1]->value) { executing = 1; } else { executing = 0; } }
#line 1387 "parser.tab.c"
    break;

  case 13: /* THENBLOCK: '{' LINES '}' ELSEBLOCK  */
#line 244 "parser.y"
                                                                { if(executing) { executing = 0;} else { executing = 1; } }
#line 1393 "parser.tab.c"
    break;

  case 14: /* ELSEBLOCK: '{' LINES '}'  */
#line 247 "parser.y"
                                                                        { executing = 1; }
#line 1399 "parser.tab.c"
    break;

  case 16: /* BOLEXPR: EXPR '<' EXPR  */
#line 254 "parser.y"
                                                                        { PrintList(yyvsp[-2]); printf("<"); PrintList(yyvsp[0]); yyval = NewNode();yyval->value = Bolexpr("<", yyvsp[-2]->value, yyvsp[0]->value); printlist(yyval); }
#line 1405 "parser.tab.c"
    break;

  case 17: /* BOLEXPR: EXPR '=' '<' EXPR  */
#line 255 "parser.y"
                                                                                        { PrintList(yyvsp[-3]); printf("<="); PrintList(yyvsp[-1]); yyval = NewNode();yyval->value = Bolexpr("<=", yyvsp[-3]->value, yyvsp[-1]->value); printlist(yyval); }
#line 1411 "parser.tab.c"
    break;

  case 18: /* BOLEXPR: EXPR '>' EXPR  */
#line 256 "parser.y"
                                                                                { PrintList(yyvsp[-2]); printf(">"); PrintList(yyvsp[0]); yyval = NewNode();yyval->value = Bolexpr(">", yyvsp[-2]->value, yyvsp[0]->value); printlist(yyval); }
#line 1417 "parser.tab.c"
    break;

  case 19: /* BOLEXPR: EXPR '>' '=' EXPR  */
#line 257 "parser.y"
                                                                                        { PrintList(yyvsp[-3]); printf(">="); PrintList(yyvsp[-1]); yyval = NewNode();yyval->value = Bolexpr(">=", yyvsp[-3]->value, yyvsp[-1]->value); printlist(yyval); }
#line 1423 "parser.tab.c"
    break;

  case 20: /* BOLEXPR: EXPR '=' '=' EXPR  */
#line 258 "parser.y"
                                                                                        { PrintList(yyvsp[-3]); printf("=="); PrintList(yyvsp[-1]); yyval = NewNode();yyval->value = Bolexpr("==", yyvsp[-3]->value, yyvsp[-1]->value); printlist(yyval); }
#line 1429 "parser.tab.c"
    break;

  case 21: /* BOLEXPR: EXPR '!' '=' EXPR  */
#line 259 "parser.y"
                                                                                        { PrintList(yyvsp[-3]); printf("!="); PrintList(yyvsp[-1]); yyval = NewNode();yyval->value = Bolexpr("!=", yyvsp[-3]->value, yyvsp[-1]->value); printlist(yyval); }
#line 1435 "parser.tab.c"
    break;

  case 22: /* EXPR: EXPR '+' TERM  */
#line 262 "parser.y"
                                                { PrintList(yyvsp[-2]); printf("+"); PrintList(yyvsp[0]); printf("="); yyval = Add(yyvsp[-2],yyvsp[0]); printlist(yyval); }
#line 1441 "parser.tab.c"
    break;

  case 23: /* EXPR: TERM  */
#line 263 "parser.y"
                                                { yyval = yyvsp[0]; }
#line 1447 "parser.tab.c"
    break;

  case 24: /* TERM: TERM '*' FACTOR  */
#line 265 "parser.y"
                                                { PrintList(yyvsp[-2]); printf("*"); PrintList(yyvsp[0]); printf("="); yyval = Multiply(yyvsp[-2],yyvsp[0]); printlist(yyval); }
#line 1453 "parser.tab.c"
    break;

  case 25: /* TERM: FACTOR  */
#line 266 "parser.y"
                                                { yyval = yyvsp[0]; }
#line 1459 "parser.tab.c"
    break;

  case 26: /* FACTOR: '(' EXPR ')'  */
#line 268 "parser.y"
                                                { yyval = yyvsp[-1]; }
#line 1465 "parser.tab.c"
    break;

  case 27: /* FACTOR: NUM  */
#line 269 "parser.y"
                                                { yyval = yylval; }
#line 1471 "parser.tab.c"
    break;

  case 28: /* FACTOR: VAR  */
#line 270 "parser.y"
                                                { yyval = lookup_symbol(yyvsp[0]->name);}
#line 1477 "parser.tab.c"
    break;

  case 29: /* FACTOR: '[' LIST ']'  */
#line 271 "parser.y"
                                                { yyval = yyvsp[-1]; }
#line 1483 "parser.tab.c"
    break;

  case 30: /* LIST: NUM EXTEND  */
#line 273 "parser.y"
                                                { yyval = NewNode(); yyval->first = yyvsp[-1]; yyval->rest = yyvsp[0]; }
#line 1489 "parser.tab.c"
    break;

  case 31: /* LIST: VAR EXTEND  */
#line 274 "parser.y"
                                                { yyval = NewNode(); yyval->first = lookup_symbol(yyvsp[-1]->name); yyval->rest = yyvsp[0]; }
#line 1495 "parser.tab.c"
    break;

  case 32: /* LIST: '[' LIST ']' EXTEND  */
#line 275 "parser.y"
                                                { yyval = NewNode(); yyval->first = yyvsp[-2]; yyval->rest = yyvsp[0]; }
#line 1501 "parser.tab.c"
    break;

  case 33: /* EXTEND: LIST  */
#line 277 "parser.y"
                                                { yyval = yyvsp[0]; }
#line 1507 "parser.tab.c"
    break;

  case 34: /* EXTEND: %empty  */
#line 278 "parser.y"
                                                { yyval = NULL; }
#line 1513 "parser.tab.c"
    break;

  case 35: /* VIZUAL: LOAD FILENAME  */
#line 284 "parser.y"
                                                        {
													FILE *fp = fopen("output/plot.py", "w");
													fprintf(fp, "import numpy as np\n");
													fprintf(fp, "import matplotlib.pyplot as plt\n");
													fprintf(fp, "with open(\"../preprocessor/%s\", \"r\") as file: data = file.read().split()  # Read the entire file and split by spaces\n", yyvsp[0]->name);
													fprintf(fp, "data = [float(x) for x in data]  # Convert the string data to floats\n");
													fclose(fp);
										      }
#line 1526 "parser.tab.c"
    break;

  case 36: /* VIZUAL: BAR AVGALL MINALL MAXALL MEDIANALL  */
#line 292 "parser.y"
                                                               {
														FILE *fp = fopen("output/plot.py", "a");
														fprintf(fp,"# Calculate statistics\n");
														fprintf(fp,"max_value = np.max(data)\n");
														fprintf(fp,"min_value = np.min(data)\n");
														fprintf(fp,"avg_value = np.mean(data)\n");
														fprintf(fp,"median_value = np.median(data)\n");
														fprintf(fp,"# Create a bar plot for the statistics\n");
														fprintf(fp,"labels = ['Max', 'Min', 'Avg', 'Median']\n");
														fprintf(fp,"values = [max_value, min_value, avg_value, median_value]\n");
														fprintf(fp,"plt.bar(labels, values, color=['red', 'green', 'blue', 'purple'])\n");
														fprintf(fp,"# Add title and labels\n");
														fprintf(fp,"plt.title('Comparison of Max, Min, Avg, and Median')\n");
														fprintf(fp,"plt.ylabel('Value')\n");
														fprintf(fp,"plt.savefig('../output/bar_all.png')\n");
														fclose(fp);
													}
#line 1548 "parser.tab.c"
    break;

  case 37: /* VIZUAL: BAR FREQUENCY  */
#line 309 "parser.y"
                                           {
														FILE *fp = fopen("output/plot.py", "a");
														fprintf(fp,"# Create a histogram for the frequency\n");
														fprintf(fp,"plt.hist(data, bins=10, color='blue', alpha=0.7)\n");
														fprintf(fp,"# Add title and labels\n");
														fprintf(fp,"plt.title('Frequency Distribution')\n");
														fprintf(fp,"plt.xlabel('Value')\n");
														fprintf(fp,"plt.ylabel('Frequency')\n");
														fprintf(fp,"plt.savefig('../output/histogram.png')\n");
														fclose(fp);
													}
#line 1564 "parser.tab.c"
    break;

  case 38: /* VIZUAL: PLOT HEATMAP  */
#line 320 "parser.y"
                                          {
														FILE *fp = fopen("output/plot.py", "a");
														fprintf(fp,"# --- turn flat data into a 2D array ---\n");
														fprintf(fp,"arr = np.array(data)\n");
														fprintf(fp,"n = int(np.sqrt(arr.size))    # if your matrix is n×n\n");
														fprintf(fp,"matrix = arr.reshape((n, n))\n");

														fprintf(fp,"# --- plot the heatmap ---\n");
														fprintf(fp,"plt.imshow(matrix, \n");
																   fprintf(fp,"interpolation='nearest',  # no smoothing\n");
																   fprintf(fp,"aspect='auto')           # let the axes scale freely\n");
														fprintf(fp,"plt.colorbar()                  # show the value scale\n");
														fprintf(fp,"plt.title('Heatmap of Output Matrix')\n");
														fprintf(fp,"plt.xlabel('Column index')\n");
														fprintf(fp,"plt.ylabel('Row index')\n");
														fprintf(fp,"plt.savefig('../output/heatmap.png')\n");
														fclose(fp);
			}
#line 1587 "parser.tab.c"
    break;

  case 39: /* VIZUAL: PLOT SCATTERPLOT  */
#line 338 "parser.y"
                                            {
														FILE *fp = fopen("output/plot.py", "a");
														fprintf(fp,"# --- prepare x and y ---\n");
														fprintf(fp,"x = np.arange(len(data))     # 0, 1, 2, … up to data length–1\n");
														fprintf(fp,"y = np.array(data)\n");
														fprintf(fp,"# --- plot ---\n");
														fprintf(fp,"plt.scatter(x, y, s=20, alpha=0.7)  # s=marker size, alpha=transparency\n");
														fprintf(fp,"plt.xlabel('Index')\n");
														fprintf(fp,"plt.ylabel('Value')\n");
														fprintf(fp,"plt.title('Scatter Plot of Loaded Data')\n");
														fprintf(fp,"plt.grid(True, linestyle='--', alpha=0.5)\n");
														fprintf(fp,"# --- show or save ---\n");
														fprintf(fp,"plt.savefig('../output/scatter.png', dpi=300, bbox_inches='tight')\n");
														fclose(fp);
			}
#line 1607 "parser.tab.c"
    break;

  case 40: /* VIZUAL: PLOT CLUSTER  */
#line 353 "parser.y"
                                         {
														FILE *fp = fopen("output/plot.py", "a");
														fprintf(fp,"from sklearn.cluster import KMeans\n");
														fprintf(fp,"# --- convert and reshape to M×2 points ---\n");
														fprintf(fp,"arr = np.array(data)\n");
														fprintf(fp,"M = arr.size // 2\n");
														fprintf(fp,"matrix = arr.reshape((M, 2))\n");
														fprintf(fp,"# --- run K-Means ---\n");
														fprintf(fp,"k = 3\n");
														fprintf(fp,"kmeans = KMeans(n_clusters=k, random_state=42)\n");
														fprintf(fp,"labels = kmeans.fit_predict(matrix)\n");
														fprintf(fp,"# --- scatter plot with colors by cluster ---\n");
														fprintf(fp,"plt.scatter(matrix[:,0], matrix[:,1],\n");
																	fprintf(fp,"c=labels,\n");
																	fprintf(fp,"cmap='tab10',\n");
																	fprintf(fp,"marker='o',\n");
																	fprintf(fp,"edgecolor='k',\n");
																	fprintf(fp,"s=50)\n");
														fprintf(fp,"# plot centers\n");
														fprintf(fp,"centers = kmeans.cluster_centers_\n");
														fprintf(fp,"plt.scatter(centers[:,0], centers[:,1],\n");
																	fprintf(fp,"c='black',\n");
																	fprintf(fp,"marker='X',\n");
																	fprintf(fp,"s=100,\n");
																	fprintf(fp,"label='Centers')\n");
														fprintf(fp,"plt.xlabel('Dimension 1')\n");
														fprintf(fp,"plt.ylabel('Dimension 2')\n");
														fprintf(fp,"plt.title(f'K-Means Clustering (k={k})')\n");
														fprintf(fp,"plt.legend()\n");
														fprintf(fp,"plt.colorbar(ticks=range(k), label='Cluster')\n");
														fprintf(fp,"plt.savefig('../output/clusters.png', dpi=300, bbox_inches='tight')\n");
														fclose(fp);
				}
#line 1645 "parser.tab.c"
    break;

  case 41: /* VIZUAL: SLICEROW '[' NUM ']'  */
#line 386 "parser.y"
                                                     {
														FILE *fp = fopen("output/plot.py", "a");
														fprintf(fp,"# --- slice row %d ---\n", (int)yyvsp[-1]->value);
														fprintf(fp,"# --- reshape data into a matrix ---\n");
														fprintf(fp,"# Suppose you know the number of columns (say 20 columns)\n");
														fprintf(fp,"num_columns = int(np.sqrt(len(data)))  # This assumes a square matrix for simplicity\n");
														fprintf(fp,"# Now reshape it into a matrix\n");
														fprintf(fp,"matrix = np.reshape(data, (-1, num_columns))  # -1 automatically figures out rows\n");
														fprintf(fp,"row = matrix[%d]\n",(int)yyvsp[-1]->value);
														fprintf(fp,"# --- plot the row as a line plot ---\n");
														fprintf(fp,"plt.plot(row)\n");
														fprintf(fp,"plt.title('Row %d of Loaded Data')\n",(int)yyvsp[-1]->value);
														fprintf(fp,"plt.xlabel('Column index')\n");
														fprintf(fp,"plt.ylabel('Value')\n");
														fprintf(fp,"plt.savefig('../output/row_%d.png', dpi=300, bbox_inches='tight')\n",(int)yyvsp[-1]->value);
														fclose(fp);
			}
#line 1667 "parser.tab.c"
    break;

  case 42: /* VIZUAL: SLICECOL '[' NUM ']'  */
#line 403 "parser.y"
                                                 {
														FILE *fp = fopen("output/plot.py", "a");
														fprintf(fp,"# Calculate the number of columns for a square matrix\n");
														fprintf(fp,"num_columns = int(np.sqrt(len(data)))\n");
														fprintf(fp,"# Reshape data into a matrix\n");
														fprintf(fp,"matrix = np.reshape(data, (-1, num_columns))  # -1 automatically figures out rows\n");
														fprintf(fp,"# Extract column %d\n", (int)yyvsp[-1]->value);
														fprintf(fp,"column = matrix[:, 5] \n");
														fprintf(fp,"# Plot the column as a line plot\n");
														fprintf(fp,"plt.plot(column)\n");
														fprintf(fp,"plt.title('Column %d of Loaded Data')\n", (int)yyvsp[-1]->value);
														fprintf(fp,"plt.xlabel('Row index')\n");
														fprintf(fp,"plt.ylabel('Value')\n");
														fprintf(fp,"plt.savefig('../output/column_%d.png', dpi=300, bbox_inches='tight')\n", (int)yyvsp[-1]->value);
														fclose(fp);
									}
#line 1688 "parser.tab.c"
    break;


#line 1692 "parser.tab.c"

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
  YY_SYMBOL_PRINT ("-> $$ =", YY_CAST (yysymbol_kind_t, yyr1[yyn]), &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;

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
  yytoken = yychar == YYEMPTY ? YYSYMBOL_YYEMPTY : YYTRANSLATE (yychar);
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
      yyerror (YY_("syntax error"));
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
  ++yynerrs;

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

  /* Pop stack until we find a state that shifts the error token.  */
  for (;;)
    {
      yyn = yypact[yystate];
      if (!yypact_value_is_default (yyn))
        {
          yyn += YYSYMBOL_YYerror;
          if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYSYMBOL_YYerror)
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
                  YY_ACCESSING_SYMBOL (yystate), yyvsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END


  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", YY_ACCESSING_SYMBOL (yyn), yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturnlab;


/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturnlab;


/*-----------------------------------------------------------.
| yyexhaustedlab -- YYNOMEM (memory exhaustion) comes here.  |
`-----------------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  goto yyreturnlab;


/*----------------------------------------------------------.
| yyreturnlab -- parsing is finished, clean up and return.  |
`----------------------------------------------------------*/
yyreturnlab:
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
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif

  return yyresult;
}

#line 421 "parser.y"


int main() {
    yyparse();
    return 0;
}
