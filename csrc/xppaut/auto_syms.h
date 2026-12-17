/* The two-letter names of the special points of AUTO that are shown in the diagram, in AUTO's table and accepted by "auto goto".  A fold
   (limit point) of equilibria and a fold of periodic orbits are different things, and AUTO's own table calls both LP.  XPP calls the
   second one CYCLE_FOLD_SYM: a point of AUTO's type 5 (the limit point of a boundary-value-type problem) that has a period.  A fold of a
   boundary value problem, which has none, stays LP.  To use another name, change this line (two letters, like the others). */
#ifndef AUTO_SYMS_H
#define AUTO_SYMS_H
#define CYCLE_FOLD_SYM "CF"
#endif
