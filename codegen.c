/* codgen.c       Generate Assembly Code for x86         07 May 18   */

/* Copyright (c) 2018 Gordon S. Novak Jr. and The University of Texas at Austin
    */

/* Starter file for CS 375 Code Generation assignment.           */
/* Written by Gordon S. Novak Jr.                  */

/* This program is free software; you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation; either version 2 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License (file gpl.text) for more details.

   You should have received a copy of the GNU General Public License
   along with this program; if not, write to the Free Software
   Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA. */

#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include "token.h"
#include "symtab.h"
#include "lexan.h"
#include "genasm.h"
#include "codegen.h"
#include "pprint.h"

void genc(TOKEN code);

/* Set DEBUGGEN to 1 for debug printouts of code generation */
#define DEBUGGEN 0

int nextlabel;    /* Next available label number */
int stkframesize;   /* total stack frame size */
int iregs[RMAX+1];        /* int regs in use */
int fregs[FMAX-FBASE+1];  /* float regs in use */

/* Top-level entry for code generator.
   pcode    = pointer to code:  (program foo (output) (progn ...))
   varsize  = size of local storage in bytes
   maxlabel = maximum label number used so far

Add this line to the end of your main program:
    gencode(parseresult, blockoffs[blocknumber], labelnumber);
The generated code is printed out; use a text editor to extract it for
your .s file.
         */

void gencode(TOKEN pcode, int varsize, int maxlabel)
  {  TOKEN name, code;
     name = pcode->operands;
     code = name->link->link;
     nextlabel = maxlabel + 1;
     clearreg();
     stkframesize = asmentry(name->stringval,varsize);
     genc(code);
     asmexit(name->stringval);
  }

/* Trivial version: always returns RBASE + 0 */
/* Get a register.   */
/* Need a type parameter or two versions for INTEGER or REAL */
int getreg(int kind)
  { if (kind == FLOAT) { 
      for (int i = FBASE; i <= FMAX; i++)
        if (fregs[i - FBASE] == 0) { 
          fregs[i - FBASE] = 1;
          return i;
        }
    } else {
      for (int i = RBASE; i <= RMAX; i++)
        if (iregs[i - RBASE] == 0) {
          iregs[i - RBASE] = 1;
          return i;
        }
    }
    return RBASE;  /* no registers available */
  }

/* Clear register used tables to mark all registers free.  */
void clearreg() {
  for (int i = RBASE; i <= RMAX; i++) iregs[i] = 0;
  for (int i = 0; i <= FMAX - FBASE; i++) fregs[i] = 0;
}

/* Mark a register unused */
void unused(int reg) {
  if (reg >= FBASE && reg <= FMAX)
    fregs[reg - FBASE] = 0;
  else if (reg >= RBASE && reg <= RMAX)
    iregs[reg] = 0;
}

/* Mark a register used */
void used(int reg) {
  if (reg >= FBASE && reg <= FMAX)
    fregs[reg - FBASE] = 1;
  else if (reg >= RBASE && reg <= RMAX)
    iregs[reg] = 1;
}


/* Operator codes for lookup in arithmetic operations */
int oparith[] = {  0,        ADDL,   SUBL,   IMULL,
                   DIVL,     0,      0,      0,
                   0,        0,      0,      0,
                   ANDL,     0,      ORL };

int oparithf[] = { 0,        ADDSD,  SUBSD,  MULSD,
                    DIVSD,   0,      0,      0,
                    0,       0,      0,      0,
                    0,       0 };

/* Operator codes for comparisons */
int invopcmp[] = { 0,  0,     0,     0,     0,     0,
                   JNE, JE,   JGE,   JG,    JL,    JLE };

int moveop(TOKEN code) {
  if (code->basicdt == REAL) return MOVSD;
  else if (code->basicdt == POINTER) return MOVQ;
  else return MOVL;
}

/* Trivial version */
/* Generate code for arithmetic expression, return a register number */
int genarith(TOKEN code)
  { int num, reg, reg2, op; 
    /* 
    num - int literal value
    reg - reg to return
    reg2 - second reg for bin ops
    op - op code for instruction
    */
    TOKEN lhs, rhs;
    
    reg = RBASE;  /* init reg for consistent return val */
    
    if (DEBUGGEN)
     { printf("genarith\n");
	     dbugprinttok(code);
     };
    if (code == NULL) return RBASE;
      
    switch ( code->tokentype ) {
      case NUMBERTOK:
        switch (code->basicdt) {
          case INTEGER:
		        num = code->intval;
		        reg = getreg(WORD);
            /* load as an immediate */
		        if ( num >= MINIMMEDIATE && num <= MAXIMMEDIATE )
		          asmimmed(MOVL, num, reg);
		        break;
	        case REAL:
		        reg = getreg(FLOAT);
		        /* Load float pt literal */
		        makeflit((float)code->realval, nextlabel);
		        asmldflit(MOVSD, nextlabel, reg);
		        nextlabel++;
		        break;
          case POINTER:
            /* null or ptr literal; treat as immediate addr */
            reg = getreg(WORD);
            asmimmed(MOVQ, code->intval, reg);
            break;
          default:
            /* otherwise treat as int literal */
            reg = getreg(WORD);
            asmimmed(MOVL, code->intval, reg);
            break;
	      }
	      break;
      case STRINGTOK:
        reg = getreg(WORD);
        makeblit(code->stringval, nextlabel);
        asmlitarg(nextlabel, reg);
        nextlabel++;
	      break;
      case IDENTIFIERTOK: 
        { SYMBOL sym = code->symentry;
          int offs = sym->offset - stkframesize;
          switch (code->basicdt) {
            case INTEGER:
              reg = getreg(WORD);
              asmld(MOVL, offs, reg, code->stringval);
              break;
            case REAL:
              reg = getreg(FLOAT);
              asmld(MOVSD, offs, reg, code->stringval);
              break;
            case POINTER:
              reg = getreg(WORD);
              asmld(MOVQ, offs, reg, code->stringval);
              break;
          }
        }
	      break;
      case OPERATOR:
        switch (code->whichval) { 
          case PLUSOP:
          case MINUSOP:
          case TIMESOP:
          case DIVIDEOP:
          case ANDOP:
          case OROP:
            lhs = code->operands;
            rhs = lhs->link;
            /* check if unary minus (rhs is NULL and op is MINUSOP) */
            if (rhs == NULL && code->whichval == MINUSOP && lhs != NULL) {
              reg = genarith(lhs);
              if (code->basicdt == REAL) { 
                int extrafreg = getreg(FLOAT);
                asmfneg(reg, extrafreg);
                unused(extrafreg);
              } else if (reg >= RBASE && reg <= RMAX) asmr(NEGL, reg);
            } else if (lhs != NULL && rhs != NULL) { 
              /* bin op */
              reg = genarith(lhs);
              /* if rhs is a funcall, save left result */
              if (rhs->tokentype == OPERATOR && rhs->whichval == FUNCALLOP) {
                asmsttemp(reg);
                unused(reg);
                reg2 = genarith(rhs);

                if (code->basicdt == REAL) reg = getreg(FLOAT);
                else reg = getreg(WORD);
                
                asmldtemp(reg);
              } else {
                reg2 = genarith(rhs);
              }

              if (code->basicdt == REAL) op = oparithf[code->whichval];
              else op = oparith[code->whichval];

              asmrr(op, reg2, reg);
              unused(reg2);
            } else if (lhs != NULL) { 
              /* left op only */
              reg = genarith(lhs);
            } else { 
              reg = RBASE; 
            }
            break;
          case EQOP:
          case NEOP:
          case LTOP:
          case LEOP:
          case GEOP:
          case GTOP:
            lhs = code->operands;
            rhs = lhs->link;
            reg = genarith(lhs);
            reg2 = genarith(rhs);
            if (code->basicdt == REAL)         asmrr(CMPSD, reg2, reg);
            else if (code->basicdt == POINTER) asmrr(CMPQ, reg2, reg);
            else                               asmrr(CMPL, reg2, reg);
            unused(reg2);
            break;
          case FLOATOP:
            reg = genarith(code->operands);
            /* convert int to float */
            reg2 = getreg(FLOAT);
            asmfloat(reg, reg2);
            unused(reg);
            reg = reg2;
            break;
          case FIXOP:
            reg = genarith(code->operands);
            /* convert float to int */
            reg2 = getreg(WORD);
            asmfix(reg, reg2);
            unused(reg);
            reg = reg2;
            break;
          case NOTOP: {
            reg = genarith(code->operands);
            /* prod 1 if operand is zero, 0 otherwise
               comp with 0 and set to 1 if eq, 0 otherwise */
            int reg0 = getreg(WORD);
            asmimmed(MOVL, 0, reg0);
            asmrr(CMPL, reg0, reg);
            unused(reg0);
            break;
          }
          case POINTEROP:
            /* ptr deref (^) */
            reg = genarith(code->operands);
            reg2 = getreg(WORD);
            asmldr(MOVL, 0, reg, reg2, "deref");
            unused(reg);
            reg = reg2;
            break;
          case AREFOP:
            reg = genaref(code, -1);
            break;
          case FUNCALLOP:
            { /* funcall as an expr */
              TOKEN arg, fnametok;
              char *fname = NULL;
              fnametok = code->operands;
              
              if (fnametok != NULL && fnametok->tokentype == IDENTIFIERTOK) {
                fname = fnametok->stringval;
                arg = fnametok->link;
              } else {
                if (code->stringval && code->stringval[0] != '\0') fname = code->stringval;
                arg = fnametok;
              }
              
              if (fname != NULL && fname[0] != '\0') {
                int i = 0;
                while (arg != NULL && i < 6) {
                  int argtype = (arg != NULL) ? arg->basicdt : code->basicdt;
                  reg = genarith(arg);
                  if (i == 0) {
                    if (argtype == REAL) { 
                      if (reg != FBASE) asmrr(MOVSD, reg, FBASE);
                    } else if (argtype == POINTER) { 
                      if (reg != RDI) asmrr(MOVQ, reg, RDI);
                    } else { 
                      if (reg != RDI) asmrr(MOVL, reg, RDI);
                    }
                  }
                  unused(reg);
                  arg = arg->link;
                  i++;
                }
                asmcall(fname);
              }
              /* ret value in eax or xmm0 depending on type */
              /* alloc reg to hold result and move immediately */
              if (code->basicdt == REAL) {
                reg = getreg(FLOAT);
                /* move result from xmm0 to alloc reg */
                if (reg != FBASE) {
                  asmrr(MOVSD, FBASE, reg);
                }
                /* dont set FBASE as unused, may still be needed */
              } else {
                reg = getreg(WORD);
                if (reg != RBASE) {
                  /* ptr ret type; use 64-bit reg and movq */
                  if (code->basicdt == POINTER) asmrr(MOVQ, RBASE, reg); 
                  else asmrr(MOVL, RBASE, reg);
                }
                /* dont set RBASE as unused, may still be needed */
              }
            }
            break;
          default:
            reg = RBASE;
            break;
        }
	      break;
      default:
        reg = RBASE;
        break;
    };
    return reg;
  }


/* Generate code for a Statement from an intermediate-code form */
void genc(TOKEN code)
  {  TOKEN tok, lhs, rhs;
     int reg, offs, labelnum;
     SYMBOL sym;
     if (code == NULL) return;
     if (DEBUGGEN)
       { printf("genc\n");
	       dbugprinttok(code);
       };
     if ( code->tokentype != OPERATOR )
       { printf("Bad code token");
	       dbugprinttok(code);
	       return;
	     };
    switch ( code->whichval ) { 
      case PROGNOP:
        tok = code->operands;
        while (tok != NULL) {
          genc(tok);
          tok = tok->link;
        }
        break;
	    case ASSIGNOP:                   /* Trivial version: handles I := e */
	      lhs = code->operands;
	      rhs = lhs->link;
	      if (rhs != NULL) { 
          reg = genarith(rhs);              /* generate rhs into a register */
	        
          if (lhs->tokentype == OPERATOR && lhs->whichval == AREFOP) {
            /* store lhs with genaref bc is arrayref */
            genaref(lhs, reg);
            unused(reg);
          } else {
            sym = lhs->symentry;
            if (sym != NULL) {
              offs = sym->offset - stkframesize; /* net offset of the var   */
              /* use rhs type if exists, otherwise use type of assignemnt */
              int store_type = code->basicdt;
              if (rhs != NULL && rhs->basicdt != 0) store_type = rhs->basicdt;
              if (sym->datatype != NULL) store_type = sym->datatype->basicdt;
              
              switch (store_type) {           /* store value into lhs  */
                case INTEGER:
                  asmst(MOVL, reg, offs, lhs->stringval);
                  break;
                case REAL:
                  asmst(MOVSD, reg, offs, lhs->stringval);
                  break;
                case POINTER:
                  asmst(MOVQ, reg, offs, lhs->stringval);
                  break;
                default:
                  /* fallback to int */
                  asmst(MOVL, reg, offs, lhs->stringval);
              };
            }
            unused(reg);
          }
	      }
        break;
	    case FUNCALLOP:
	      reg = genfun(code);
	      break;
	    case GOTOOP:
        if (code->operands != NULL) {
          labelnum = code->operands->whichval;
	        asmjump(JMP, labelnum);
	      }
	      break;
	    case LABELOP:
        /* label def */
        if (code->operands != NULL) {
          labelnum = code->operands->whichval;
	        asmlabel(labelnum);
	      }
	      break;
      case IFOP:
        {
          TOKEN tfstmt, ifBody, elseBody; // tfstmt => true false statement
          int postiflabel, elselabel, cmp;
          tfstmt = code->operands;
          if (tfstmt != NULL) {
            ifBody = tfstmt->link;
            elseBody = (ifBody != NULL) ? ifBody->link : NULL;
            postiflabel = nextlabel++;
            reg = genarith(tfstmt);
            unused(reg);
            /* get the cmp op but use inverse bc we want to jmp when false*/
            if (tfstmt->tokentype == OPERATOR && tfstmt->whichval >= EQOP && tfstmt->whichval <= GTOP) {
              cmp = invopcmp[tfstmt->whichval];
            } else {
              cmp = JE;  /* for bool exprs */
            }
            if (elseBody == NULL) {
              /* if no else, jump over ifBody when tfstmt is false */
              asmjump(cmp, postiflabel);
              if (ifBody != NULL) genc(ifBody);
              asmlabel(postiflabel);
            } else {
              /* jump to else when tfstmt is false */
              elselabel = nextlabel++;
              asmjump(cmp, elselabel); // if false, jump to else
              if (ifBody != NULL) genc(ifBody); // then
              asmjump(JMP, postiflabel); // jump to after if
              asmlabel(elselabel);
              genc(elseBody); // else
              asmlabel(postiflabel);
            }
          }
        }
        break;
	  };
  }

/* Generate code for a function call */
int genfun(TOKEN code) {
  TOKEN arg;
  int reg, i;
  char *fname;
  if (code == NULL) return RBASE;
  
  /* get function name */
  fname = code->operands->stringval;
  arg = code->operands->link;  /* args start after fname */
   
  i = 0;
  if (DEBUGGEN) printf("genfun: %s\n", fname);
  /* process args in order */
  while (arg != NULL) {
    if (DEBUGGEN) printf("  arg %d\n", i);
    /* handle special cases for first arg */
    if (i == 0) {
      int argtype = arg->basicdt;
      /* treat str lits as ptrs */
      if (arg->tokentype == STRINGTOK) {
        argtype = POINTER;
        /* load str addr into rdi */
        makeblit(arg->stringval, nextlabel);
        asmlitarg(nextlabel, RDI);
        nextlabel++;
      } else {
        reg = genarith(arg);
        if (argtype == REAL) {
          /* float arg into xmm0 */
          if (reg != FBASE) asmrr(MOVSD, reg, FBASE);
        } else if (argtype == POINTER) { 
          /* ptr arg into rdi */
          if (reg != RDI) asmrr(MOVQ, reg, RDI);
        } else {
          /* int arg into rdi */
          if (reg != RDI) asmrr(MOVL, reg, RDI);
        }
        unused(reg);
      }
    } else {
      reg = genarith(arg);
      unused(reg);
    }
    arg = arg->link;
    i++;
  }
  /* call the func */
  asmcall(fname);
  /* result int eax for int, xmm0 for float */
  if (code->basicdt == REAL) return FBASE;  /* xmm0 */
  else return RBASE;  /* eax */
}

/* Generate code for array references and pointers */
/* In Pascal, a (^ ...) can only occur as first argument of an aref. */
/* If storereg < 0, generates a load and returns register number;
   else, generates a store from storereg. */
int genaref(TOKEN code, int storereg) { 
  TOKEN array, subs;
  int areg, subreg, offset, reg;
  array = code->operands;
  subs = array->link;
  
  /* check if ptr is deref */
  if (array->tokentype == OPERATOR && array->whichval == POINTEROP) {    
    /* get ptr val into a reg */
    areg = genarith(array->operands);
    
    /* check if subs is a const */
    if (subs->tokentype == NUMBERTOK) {
      offset = subs->intval;
      
      if (storereg >= 0) {
        /* store op */
        asmstr(moveop(code), storereg, offset, areg, "^.");
        unused(areg);
        return RBASE;
      } else {
        /* load op */
        reg = getreg(code->basicdt == REAL ? FLOAT : WORD);
        asmldr(moveop(code), offset, areg, reg, "^.");
        unused(areg);
        return reg;
      }
    } else {
      /* subs is not a const expr */
      subreg = genarith(subs);
      unused(areg);
      unused(subreg);
      return RBASE;
    }
  } else {
    /* regular array ref */
    /* base offset of array rel to rbp */
    int baseoff = array->symentry->offset - stkframesize;

    /* subs is displacement from start */
    int isconst = (subs->tokentype == NUMBERTOK);

    int totaloff = isconst ? baseoff + subs->intval : baseoff;

    if (!isconst) subreg = genarith(subs);

    if (storereg >= 0) {
      asmst(moveop(code), storereg, totaloff, "array element");
      if (!isconst) unused(subreg);
      return RBASE;
    } else {
      reg = getreg(code->basicdt == REAL ? FLOAT : WORD);
      asmld(moveop(code), totaloff, reg, "array element");
      if (!isconst) unused(subreg);
      return reg;
    }
  }
}