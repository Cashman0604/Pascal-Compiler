/* lexanc.c         14 Feb 01; 31 May 12; 11 Jan 18; 20 Jan 24       */

/* This file contains code stubs for the lexical analyzer.
   Rename this file to be lexanc.c and fill in the stubs.    */

/* Copyright (c) 2024 Gordon S. Novak Jr. and
   The University of Texas at Austin. */

/*
    This program is free software: you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <math.h>  // Add this at top of file
#include "token.h"
#include "lexan.h"

extern int CHARCLASS[];

int isreserved (char str[]);
int isoperator (char str[]);
int assignoperator (char op[]);
int assigndelimiter (char del[]);

/* This file will work as given with an input file consisting only
   of integers separated by blanks:
   make lex1
   lex1
   12345 123    345  357
   */

/* Skip blanks and whitespace.  Expand this function to skip comments too. */
void skipblanks ()
  {
      int c;
      int c2;
      while ((c = peekchar()) != EOF
             && (c == ' ' || c == '\n' || c == '\t' 
             || (c == '/' && peek2char() == '/')
             || (c == '{') || (c == '(' && peek2char() == '*')
            )
            ) {
          int multiline = 0;
          int multiclosed = 0;
          if (c == '/' && peek2char() == '/') {
            // if see //, continue until hit a newline
            
            while ((c2 = peekchar()) != EOF && c2 != '\n') {
              /**
               * Certain Pascal rules about nested // comments
               * IDK if this is something we need to worry about, but I wanted to 
               * handle it if it is necessary.
               * Reference - https://www.freepascal.org/docs-html/3.0.0/ref/refse2.html
               */
              if (c2 == '{') {
                multiline = 1;
              }
              if ((c2 == '(' && peek2char() == '*')) {
                multiline = 2;
              }
              if (multiline) {
                // check if the comment is closed on the same line
                if (multiline == 1 && c2 == '}') {
                  multiclosed = 1;
                  multiline = 0;
                } else if (multiline == 2 && c2 == '*' && peek2char() == ')') {
                  multiclosed = 1;
                  multiline = 0;
                }
              }
              getchar();
            }
          }
          if (multiline && !multiclosed) printf("Invalid nested Delphi comment\n");

          // if see {, continue until see }
          if (c == '{') {
            while ((c2 = peekchar()) != EOF && c2 != '}') {
              getchar();
            }
          } 

          // if see (*, continue until see *)
          if (c == '(' && peek2char() == '*') {
            getchar();
            getchar();
            while ((c2 = peekchar()) != EOF 
                    && (c2 != '*' || peek2char() != ')')) {
              getchar();
            }
            if (c2 != EOF) getchar();
          } 
          getchar();
        }
    }

/* Get identifiers and reserved words */
TOKEN identifier (TOKEN tok)
  {
    int c;
    int i = 0;
    char str[16]; // 15 + '\0'
    while ((c = peekchar()) != EOF && (CHARCLASS[c] == ALPHA || CHARCLASS[c] == NUMERIC) && i < 15) 
    { // can be combo of alpha and numberic
      str[i++] = getchar();
    }
    str[i] = '\0';

    c = peekchar();
    if (i >= 15 && ((CHARCLASS[c] == ALPHA || CHARCLASS[c] == NUMERIC)))
    {
      // Remove extra characters past the 15th
      while ((c = peekchar()) != EOF && (CHARCLASS[c] == ALPHA || CHARCLASS[c] == NUMERIC))
      {
        getchar();
      }
    }
    
    int res;
    // assign type and val
    if ((res = isreserved(str)) != 0) {
      tok->tokentype = RESERVED;
      tok->whichval = res;
    } else if ((res = isoperator(str)) != 0) {
      // some alphas treated as operators, so handled here
      tok->tokentype = OPERATOR;
      tok->whichval = res;
    } else {
      tok->tokentype = IDENTIFIERTOK;
      strcpy(tok->stringval, str); // copy in the identifier
    }

    return tok;
    }

/* whether or not a char[] is a reserved word and which one if so */
int isreserved (char str[]) {
  char *reserved[] = {
    "array", "begin", "case", "const", "do", "downto", "else", "end", "file", "for", "function", 
    "goto", "if", "label", "nil", "of", "packed", "procedure", "program", "record", "repeat", 
    "set", "then", "to", "type", "until", "var", "while", "with"
  };
  for (int i = 0; i < 29; i++) {
    if (strcmp(str, reserved[i]) == 0) return i + 1;
  }
  return 0;
}

/* whether or not a char[] is an operator and which one if so */
int isoperator (char str[]) {
  char *operator[] = {
    "and", "or", "not", "div", "mod", "in"
  };
  for (int i = 0; i < 6; i++) {
    // making this a one line if causes errors for some reasons
    if (strcmp(str, operator[i]) == 0) {
      return i + 1 + 13; // 13 is offest for these ops
    }
  }
  return 0;
}

TOKEN getstring (TOKEN tok)
  {
    getchar(); // get initial ' out

    tok->tokentype = STRINGTOK;

    char str[16]; // 15 + '\0'
    int c;
    int i = 0;
    /**
     * (c != '\'' || peek2char() == '\'')
     * if the next 2 chars are ' then it's okay since that's escaped
     */
    while ((c = peekchar()) != EOF && (c != '\'' || peek2char() == '\'') && i < 15) {
      // handle '', skip one ' and read that next ' in
      if ((c == '\'' && peek2char() == '\'')) getchar();
      str[i++] = getchar();
    }
    str[i] = '\0';

    // burn anything above 15 char
    if (i >= 15 && (peekchar() != '\'' || peek2char() == '\'')) {
      // same as above but doesn't store in str
      while ((c = peekchar()) != EOF && (c != '\''|| peek2char() == '\'')) {
        if ((c == '\'' && peek2char() == '\'')) getchar();
        getchar();
      }
    }
    if (peekchar() == '\'') getchar(); // burn terminal '

    strcpy(tok->stringval, str);

    return tok;
    }

TOKEN special (TOKEN tok)
  {
    char op[3];
    op[0] = getchar(); // at least 1 char
    //  handle 2 char specials
    if ((op[0] == ':' && peekchar() == '=') 
      || (op[0] == '<' && (peekchar() == '>' || peekchar() == '=')) 
      || (op[0] == '>' && peekchar() == '=')) 
    { // 2 char operators
      tok->tokentype = OPERATOR;
      op[1] = getchar();
      op[2] = '\0';
    } else if (op[0] == '.' && peekchar() =='.') {
      // 2 char delimiters
      tok->tokentype = DELIMITER;
      op[1] = getchar();
      op[2] = '\0';
    } else {
      // assign 1 char specials
      op[1] = '\0';
      if (assignoperator(op) != 0) tok->tokentype = OPERATOR; 
      else tok->tokentype = DELIMITER;
    }

    // assign the value
    if (tok->tokentype == OPERATOR) tok->whichval = assignoperator(op);
    else tok->whichval = assigndelimiter(op);
    
    return tok;
    }

/* whether or not a char[] is an operator and which one if so */
int assignoperator (char op[]) {
  char *operators[] = { "+", "-", "*", "/", ":=", "=", "<>", "<", "<=", ">=", ">", "^", "." };
  for (int i = 0; i < 13; i++) {
    if (strcmp(op, operators[i]) == 0) return i + 1;
  }
  return 0;
}

/* whether or not a char[] is a delimiter and which one if so */
int assigndelimiter (char del[]) {
  char *delimiters[] = { ",", ";", ":", "(", ")", "[", "]", ".." };
  for (int i = 0; i < 8; i++) {
    if (strcmp(del, delimiters[i]) == 0) return i + 1;
  }
  return 0;
}

TOKEN number (TOKEN tok)
{
    long num = 0; // front half of the num
    double frac = 0.0; // decimal/fraction part of number
    int exp = 0; // exponent value
    int expsign = 1;
    int isdec = 0; // if it's a decimal
    int isexp = 0; // if has exponent
    int c, charval;

    int ioor = 0; // int out of range
    int foor = 0; // float out of range
    
    // int
    int droppedint = 0; // number of ints dropped past LONG_MAX
    while ((c = peekchar()) != EOF && CHARCLASS[c] == NUMERIC) {
      c = getchar();
      charval = (c - '0');
      if (num <= (__LONG_MAX__ - charval) / 10) num = num * 10 + charval;
      else {
        // mark overflow and count # of dropped digits
        droppedint++;
        ioor = 1;
      }
    }

    // decimal
    int insigzero = 0; // # of not significant 0s
    int hitsigs = 0; // has hit the significant portion
    int hasdec = 0; // has a significant decimal
    if (peekchar() == '.' && CHARCLASS[peek2char()] == NUMERIC) {
      isdec = 1;
      getchar(); // burn .

      double dec_placement = 0.1; // 10^x place of the digit
      int sigdig = 0; // # of sigdigs processed
      while ((c = peekchar()) != EOF && CHARCLASS[c] == NUMERIC) {
        c = getchar();
        charval = (c - '0');

        // deal with inisig zeroes
        if (!hitsigs && charval == 0) {
          insigzero++;
          continue;
        } else {
          hitsigs = 1;
          hasdec = 1;
        }

        if (sigdig < 15) { // limit sigdigs
          frac += charval * dec_placement;
          dec_placement *= 0.1;
        }

        sigdig++;
      }
    }

    // exponent
    if (peekchar() == 'e') {
      isexp = 1;
      getchar(); // burn e

      if ((c = peekchar()) == '+' || c == '-') {
        expsign = c == '+' ? 1 : -1;
        getchar(); // burn +/-
      }

      while ((c = peekchar()) != EOF && CHARCLASS[c] == NUMERIC) {
        c = getchar();
        charval = (c - '0');
        // could limit to just 3 digs, but too lazy, and is checked later
        if (exp <= (__INT_MAX__ - charval) / 10) exp = exp * 10 + charval;
        else {
          exp = __INT_MAX__;
          foor = 1;
        }
      }
    }

    tok->tokentype = NUMBERTOK;

    if (isdec || isexp) {
      ioor = 0; // if is dec, ignore ioor issues
      tok->basicdt = REAL;
      double res = (double)num + frac;

      // adjust exponent
      if (isexp) res *= pow(10.0, expsign * exp);
      // adjust for insig zeroes
      if (insigzero && hasdec) res *= pow(10.0, -insigzero);
      // adjust for dropped ints
      if (droppedint) res *= pow(10.0, droppedint);

      // out of range errors
      if (res > 3.402823E+38) foor = 1;
      if (res < 1.175495E-38 && res > 0) foor = 1;

      // if no errors, set val
      if (!(ioor || foor)) tok->realval = res;
    } else {
      // handle num out of range here
      if (num > __INT_MAX__) ioor = 1;
      tok->basicdt = INTEGER;
      if (!(ioor || foor)) tok->intval = (int)num;
    }

    // Error handling
    if (ioor || foor) {
      tok->basicdt = foor ? REAL : INTEGER;
      if (foor) {
        tok->realval = 0.0;
        printf("Floating number out of range\n");
      }
      else {
        tok->intval = 0;
        printf("Integer number out of range\n");
      }
    }
    
    return tok;
}
