%{     /* pars1.y    Pascal Parser      Gordon S. Novak Jr.  ; 10 Jan 24   */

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

%}

/* Order of tokens corresponds to tokendefs.c; do not change */

%token IDENTIFIER STRING NUMBER   /* token types */

%token PLUS MINUS TIMES DIVIDE    /* Operators */
%token ASSIGN EQ NE LT LE GE GT POINT DOT AND OR NOT DIV MOD IN

%token COMMA                      /* Delimiters */
%token SEMICOLON COLON LPAREN RPAREN LBRACKET RBRACKET DOTDOT

%token ARRAY BEGINBEGIN           /* Lex uses BEGIN */
%token CASE CONST DO DOWNTO ELSE END FILEFILE FOR FUNCTION GOTO IF LABEL NIL
%token OF PACKED PROCEDURE PROGRAM RECORD REPEAT SET THEN TO TYPE UNTIL
%token VAR WHILE WITH

%right thenthen ELSE // Same precedence, but "shift" wins.

%start program

%%

program           : PROGRAM IDENTIFIER LPAREN id_list RPAREN SEMICOLON lblock DOT 
                                                        { parseresult = makeprogram($2, $4, $7); }
                  ;
unsigned_constant : NUMBER 
                  | NIL { $$ = makeintc(0); $$->basicdt = POINTER; }
                  | STRING
                  ;
sign              : PLUS 
                  | MINUS
                  ;
constant          : sign IDENTIFIER { $$ = unaryop($1, findid($2)); }
                  | IDENTIFIER { $$ = findid($1); }
                  | sign NUMBER { $$ = unaryop($1, $2); }
                  | NUMBER
                  | STRING
                  ;
id_list           : IDENTIFIER { $$ = copytok($1); }
                  | id_list COMMA IDENTIFIER { $$ = cons(copytok($3), $1); }
                  ;
simple_type       : IDENTIFIER { $$ = findtype($1); }
                  | LPAREN id_list RPAREN { $$ = instenum($2); }
                  | constant DOTDOT constant { $$ = instdotdot($1, $2, $3); }
                  ;
simple_type_list  : simple_type 
                  | simple_type_list COMMA simple_type { $$ = cons($3, $1); }
                  ;
type              : simple_type
                  | ARRAY LBRACKET simple_type_list RBRACKET OF type
                      { TOKEN cur = $3; TOKEN res = $6; while (cur != NULL) { res = instarray(cur, res); cur = cur->link; } $$ = res; }
                  | RECORD field_list END { $$ = instrec($1, $2); }
                  | POINT IDENTIFIER { $$ = instpoint($1, $2); }
                  ;
fields            : id_list COLON type { $$ = instfields($1, $3); }
                  ;
field_list        : fields 
                  | field_list SEMICOLON fields { $$ = nconc($1, $3); }
                  ;
expr_list         : expression 
                  | expr_list COMMA expression { $$ = cons($1, $3); }
                  ;
variable          : IDENTIFIER                           { $$ = findid($1); }
                  | variable LBRACKET expr_list RBRACKET { $$ = arrayref($1, $2, $3, $4); }
                  | variable DOT IDENTIFIER              { $$ = reducedot($1, makeop(DOTOP), $3); }
                  | variable POINT                       { $$ = dopoint($1, makeop(POINTEROP)); }
                  ;
factor            : unsigned_constant
                  | variable
                  | funcall
                  | LPAREN expression RPAREN    { $$ = $2; }
                  | NOT factor                  { $$ = unaryop($1, $2); }
                  ;
funcall           : IDENTIFIER LPAREN expr_list RPAREN  { $$ = makefuncall(makeop(FUNCALLOP), $1, $3); }
                  ;
times_op          : TIMES | DIVIDE | DIV | MOD | AND
                  ;
term              : term times_op factor { $$ = binop($2, $1, $3); }
                  | factor
                  ;
plus_op           : PLUS | MINUS | OR
                  ;
simple_expression : sign term { $$ = unaryop($1, $2); }
                  | term
                  | simple_expression plus_op term { $$ = binop($2, $1, $3); }
                  ;
compare_op        : EQ | LT | GT | NE | LE | GE | IN
                  ;
expression        : expression compare_op simple_expression { $$ = binop($2, $1, $3); }
                  | simple_expression                       { $$ = $1; }
                  ;

numlist           : NUMBER  { instlabel($1); $$ = $1; }
                  | numlist COMMA NUMBER { instlabel($3); $$ = $1; }
                  ;
lblock            : LABEL numlist SEMICOLON cblock { $$ = $4; }
                  | cblock
                  ;
cdef              : IDENTIFIER EQ constant { instconst($1, $3); $$ = $1; }
                  ;
cdef_list         : /* empty */
                  | cdef_list cdef SEMICOLON { $$ = cons($2, $1); }
                  ;
cblock            : CONST cdef_list tblock { $$ = $3; }
                  | tblock
                  ;
tdef              : IDENTIFIER EQ type { insttype($1, $3); $$ = $1; }
                  ;
tdef_list         : /* empty */
                  | tdef_list tdef SEMICOLON { $$ = cons($2, $1); }
                  ;
tblock            : TYPE tdef_list vblock { $$ = $3; }
                  | vblock
                  ;
vdef              : id_list COLON type { instvars($1, $3); $$ = $1; }
                  ;
vdef_list         : /* empty */
                  | vdef_list vdef SEMICOLON { $$ = cons($2, $1); }
                  ;
vblock            : VAR vdef_list block { $$ = $3; }
                  | block
                  ;
block             : BEGINBEGIN statement endpart { $$ = makeprogn($1, cons($2, $3)); }
                  ;
endpart           : SEMICOLON statement endpart    { $$ = cons($2, $3); }
                  | END                            { $$ = NULL; }
                  ;
label             : NUMBER COLON statement { $$ = dolabel($1, $2, $3); }
                  ;
statement         : BEGINBEGIN statement endpart       { $$ = makeprogn($1,cons($2, $3)); }
                  | IF expression THEN statement endif { $$ = makeif($1, $2, $4, $5); }
                  | variable ASSIGN expression         { $$ = binop($2, $1, $3); }
                  | funcall
                  | WHILE expression DO statement      { $$ = makewhile($1, $2, $3, $4); }
                  | REPEAT statement_list UNTIL expression { $$ = makerepeat($1, $2, $3, $4); }
                  | FOR IDENTIFIER ASSIGN expression TO expression DO statement 
                                { $$ = makefor(1, $1, binop($3, findid($2), $4), $5, $6, $7, $8); }
                  | GOTO NUMBER                    { $$ = dogoto($1, $2); }
                  | label
                  ;
endif             :  ELSE statement                 { $$ = $2; }
                  |  /* empty */                       { $$ = NULL; }
                  ;
statement_list    : statement
                  | statement_list SEMICOLON statement  { $$ = cons($3, $1); }
                  ;
%%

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