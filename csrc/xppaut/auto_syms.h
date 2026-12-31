/* The two-letter names of the special points of AUTO that are shown in the diagram, in AUTO's table and accepted by "auto goto".  A fold
   (limit point) of equilibria and a fold of periodic orbits are different things, and AUTO's own table calls both LP.  XPP calls the
   second one CYCLE_FOLD_SYM: a point of AUTO's type 5 (the limit point of a boundary-value-type problem) on a branch of periodic orbits of a
   one-parameter continuation (AUTO gives those a negative branch number).  A fold of any other boundary value problem, a homoclinic orbit for
   example, stays LP.  To use another name, change this line (two letters, like the others). */
#ifndef AUTO_SYMS_H
#define AUTO_SYMS_H
#define CYCLE_FOLD_SYM "CF"

/* Why a run of AUTO ended (AutoEndKind, set by the core where it decides to stop; see auto_report_end in auto_nox.c). */
#define AEND_NONE  0
#define AEND_NMAX  1    /* Nmax steps were taken */
#define AEND_PAR   2    /* the first parameter left [Par Min,Par Max] */
#define AEND_NORM  3    /* the L2 norm left [Norm Min,Norm Max] */
#define AEND_ABORT 4    /* ABORT or Esc */
#define AEND_LOOP  5    /* the branch closed on itself */
#define AEND_UZ    6    /* a user-defined stop value (the bounds of the second parameter are two of them) */
#define AEND_FAIL  7    /* Newton failed (AutoFailKind: 1 even with the smallest step, 2 with a fixed step, 3 while switching branches) */
extern int AutoEndKind,AutoEndStep,AutoFailKind;
extern double AutoEndVal;
/* the progress of a run that is going on, and whether it was stopped by hand (autevd.c) */
extern int AutoProgStep,AutoProgBr,AutoProgOn,AutoAbortFlag,AutoStartIrs;
extern double AutoProgPar,AutoProgNorm;
#endif
