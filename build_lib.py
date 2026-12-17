#!/usr/bin/env python3
"""
Build pyxpp/_libxpp.{so,dylib} from the vendored XPPAUT sources.

Steps
  1. copy csrc/xppaut/* to build/src
  2. apply source patches (PATCHES below): rename XPP's interactive X11
     dialog primitives to gui_<name> so headless.c's versions are used,
     stop do_main() before it enters the X event loop, rename the CLI main(),
     and give AUTO a per-model scratch directory instead of $HOME
  3. compile every .c with the vendored Xlib *headers* (csrc/include) and
     -include csrc/force.h, which turns every exit() into pyxpp_exit()
  4. link with csrc/nox11.c (no-op Xlib) and csrc/headless.c.  There is no
     -lX11: the result has no X11 runtime dependency at all.

Windows: build with MinGW-w64 gcc, natively (sys.platform == "win32", gcc on
PATH or CC=gcc) or cross-compiled from Linux (--cc x86_64-w64-mingw32-gcc, or
--target windows).  The result is pyxpp/_libxpp.dll; csrc/win holds the few
POSIX headers MinGW lacks and is only used for that build.

Usage:  python build_lib.py [--jobs N] [--debug] [--cc CC] [--target windows]
"""
import argparse
import concurrent.futures as cf
import os
import re
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CSRC = ROOT / "csrc"
UPSTREAM = CSRC / "xppaut"
BUILD = ROOT / "build"
SRC = BUILD / "src"
OBJ = BUILD / "obj"

# (file, regex on a whole line, replacement).  Each must match exactly once.
PATCHES = [
    # dialog primitives -> gui_* (headless.c supplies the real ones)
    ("ggets.c", r"^int new_string\(", "int gui_new_string("),
    ("ggets.c", r"^int new_float\(", "int gui_new_float("),
    ("ggets.c", r"^ int new_int\(", " int gui_new_int("),
    ("ggets.c", r"^int get_mouse_xy\(", "int gui_get_mouse_xy("),
    ("pop_list.c", r"^int pop_up_list\(", "int gui_pop_up_list("),
    ("pop_list.c", r"^int two_choice\(", "int gui_two_choice("),
    ("pop_list.c", r"^int do_string_box\(", "int gui_do_string_box("),
    ("pop_list.c", r"^void respond_box\(", "void gui_respond_box("),
    ("choice_box.c", r"^int do_choice_box\(", "int gui_do_choice_box("),
    ("dialog_box.c", r"^int get_dialog\(", "int gui_get_dialog("),
    ("rubber.c", r"^int rubber\(", "int gui_rubber("),
    ("auto_x11.c", r"^void traverse_diagram\(\)", "void gui_traverse_diagram()"),
    ("init_conds.c", r"^int file_selector\(", "int gui_file_selector("),
    ("edit_rhs.c", r"^int do_edit_box\(", "int gui_do_edit_box("),
    ("calc.c", r"^void q_calc\(\)", "void gui_q_calc()"),
    ("torus.c", r"^void choose_torus\(\)", "void gui_choose_torus()"),
    # upstream bug: empty column/variable/parameter list in "fIt data"
    # dereferences a NULL strtok() result
    ("do_fit.c", r"if\(item\[0\]==0L?\)return;", "if(item==NULL||item[0]==0)return;"),
    # CLI entry point is not part of the library
    ("my_rhs.c", r"^int main\(argc,argv\)", "int xppaut_cli_main(argc,argv)"),
    # XPP bug: twod_hist() caps the 2D histogram at MAXSTOR-1 cells but two_d_hist()
    # fills nbins1*nbins2 of them (default 100x100 = 10000 > MAXSTOR 5000): a heap
    # overflow.  Refuse that case with XPP's own message instead.
    ("histogram.c", r"^   hist_len=length;$",
     '   if(hist_inf.nbins*hist_inf.nbins2>length){err_msg("Too many bins: nbins1*nbins2 must be below MAXSTOR");'
     'return(-1);}\n   hist_len=length;'),
    # XPP bug: @ jac_eps and @ newt_tol in an .ode file set NEWT_ERR / EVEC_ERR but clear
    # only their own flags, so the defaults (1e-3) overwrite them afterwards
    ("load_eqn.c", r"^     \tNEWT_ERR=atof\(s2\);$", "     \tNEWT_ERR=atof(s2); notAlreadySet.NEWT_ERR=0;"),
    ("load_eqn.c", r"^     \tEVEC_ERR=atof\(s2\);$", "     \tEVEC_ERR=atof(s2); notAlreadySet.EVEC_ERR=0;"),
    # keep a log file chosen by Python instead of forcing stdout
    ("main.c", r"^  logfile=stdout;", "  if(logfile==NULL) logfile=stdout;"),
    # stop after initialisation instead of entering the X event loop
    ("main.c", r"^do_events\(min_wid,min_hgt\);", "/* pyxpp: event loop removed */"),
    # per-model AUTO scratch directory
    ("auto_nox.c", r'char\* HOME = getenv\("HOME"\);', 'char* HOME = pyxpp_auto_home();'),
    # AUTO bug: the header line of every solution in fort.8 (.s) is written with "%5ld"
    # fields and no separator.  Once a field needs 5 digits it runs into the one before
    # (nrowpr = rows per solution >= 10000: NTST*NCOL >= ~5000/(rows per mesh point),
    # e.g. NTST >= 1249 with NCOL 4 for a 2-variable orbit), every reader then misparses
    # the header, a restart from a label fails ("Restart label not found") and XPP
    # crashed on the missing fort.8.  " %4ld" is byte-identical for values below 10000
    # and keeps larger ones apart (all readers parse by whitespace).
    ("autlib1.c", r'fprintf\(fp8,"%5ld",', 'fprintf(fp8," %4ld",', 21),
    # ... and copying a missing .s file to fort.3 (restart after the files were removed)
    ("auto_nox.c", r'^ fo=fopen\(old,"r"\);\n fn=fopen\(new,"w"\);$',
     ' fo=fopen(old,"r");\n if(fo==NULL)return;  /* pyxpp */\n fn=fopen(new,"w");\n'
     ' if(fn==NULL){fclose(fo);return;}'),
    # File > Import orbit (and draw-labelled) copy a stored solution into the data
    # storage without checking its length against MAXSTOR (a heap overflow for long meshes)
    ("auto_nox.c", r"^  nstor=ndim;$",
     '  nstor=ndim;\n  if(flg!=0&&nrow>MAXSTOR){auto_err("Orbit longer than the storage: increase MAXSTOR");'
     'fclose(fp);return;}  /* pyxpp */'),
    # XPPAUT 8.5, Sing pts > All 2D: keep the equilibria it found (sorted by x) for Python
    ("alleq.c", r"^  qsort\(root,nroot,2\*sizeof\(double\),cmp_x\);$",
     "  qsort(root,nroot,2*sizeof(double),cmp_x);\n  pyxpp_alleq_note(nroot,&root[0][0],ax,ay);  /* pyxpp */"),
]
# prototypes for the functions the patches call
PROTOTYPES = {"auto_nox.c": "char *pyxpp_auto_home(void);\n",
              "alleq.c": "void pyxpp_alleq_note(int n, const double *xy, int ax, int ay);\n"}
# code added at the end of a file: readers for XPP's own (static) tables
APPENDS = {"codim2.c": r"""

/* pyxpp: read the table of codim-2 points and branch ends (XPPAUT 8.5) */
int pyxpp_c2_count(void) { return nrows; }
int pyxpp_c2_row(int k, int *ints, double *dbl, char *txt, double *u, int maxu)
{
  /* ints: type kind curve icp1 icp2 oneparam ibr lab nunst nstab rev nu
     dbl:  p1 p2 per par[0..7]
     txt:  type name (8) name1 (12) name2 (12) eig (72) = 104 bytes */
  int i;
  C2ROW *r;
  if (k < 0 || k >= nrows) return -1;
  r = &rows[k];
  ints[0] = r->type; ints[1] = r->kind; ints[2] = r->curve; ints[3] = r->icp1; ints[4] = r->icp2;
  ints[5] = r->oneparam; ints[6] = r->ibr; ints[7] = r->lab; ints[8] = r->nunst; ints[9] = r->nstab;
  ints[10] = r->rev; ints[11] = r->nu;
  dbl[0] = r->p1; dbl[1] = r->p2; dbl[2] = r->per;
  for (i = 0; i < 8; i++) dbl[3 + i] = r->par[i];
  memset(txt, 0, 104);
  strncpy(txt, (r->type >= 0 && r->type < C2_NALL) ? c2_names[r->type] : "?", 7);
  strncpy(txt + 8, r->name1, 11);
  strncpy(txt + 20, r->name2, 11);
  strncpy(txt + 32, r->eig, 71);
  for (i = 0; i < r->nu && i < maxu; i++) u[i] = r->u ? r->u[i] : 0.0;
  return 0;
}
"""}

DEFINES = [
    "-DNOERRNO", "-DNON_UNIX_STDIO", "-DAUTO", "-DCVODE_YES", "-DHAVEDLL",
    "-DMYSTR1=8.5", "-DMYSTR2=2",
]


def apply_patches():
    if SRC.exists():
        shutil.rmtree(SRC)
    shutil.copytree(UPSTREAM, SRC)
    for fname, pat, rep, *count in PATCHES:
        p = SRC / fname
        text = p.read_text(errors="replace")
        rx = re.compile(pat, re.M)
        hits = rx.findall(text)
        # an optional 4th element is the exact number of matches expected;
        # the HOME replacement legitimately matches twice in auto_nox.c
        if count:
            if len(hits) != count[0]:
                sys.exit(f"patch failed: {fname}: {pat!r} matched {len(hits)} times, not {count[0]}")
        elif len(hits) == 0 or (len(hits) > 1 and "HOME" not in pat and "item" not in pat):
            sys.exit(f"patch failed: {fname}: {pat!r} matched {len(hits)} times")
        text = rx.sub(rep.replace("\\", "\\\\"), text)
        p.write_text(text)
    for fname, proto in PROTOTYPES.items():
        p = SRC / fname
        text = p.read_text(errors="replace")
        # after the last #include
        idx = text.rfind("#include")
        idx = text.find("\n", idx) + 1
        p.write_text(text[:idx] + proto + text[idx:])
    for fname, code in APPENDS.items():
        p = SRC / fname
        p.write_text(p.read_text(errors="replace") + code)
    (SRC / "nox11.c").write_text((CSRC / "nox11.c").read_text())
    (SRC / "headless.c").write_text((CSRC / "headless.c").read_text())


def compile_one(cc, cflags, c):
    o = OBJ / (c.stem + ".o")
    cmd = [cc, *cflags, "-c", str(c), "-o", str(o)]
    r = subprocess.run(cmd, capture_output=True, text=True, errors="replace")
    if r.returncode != 0:
        return c.name, r.stderr
    return c.name, None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--jobs", type=int, default=min(16, os.cpu_count() or 4))   # at most 16: no bursts on big machines
    ap.add_argument("--debug", action="store_true")
    ap.add_argument("--cc", default=os.environ.get("CC"))
    ap.add_argument("--target", choices=["native", "windows"], default="native")
    a = ap.parse_args()
    windows = (sys.platform == "win32" or a.target == "windows"
               or "mingw" in os.path.basename(a.cc or ""))
    if a.cc is None:
        if sys.platform == "win32":
            a.cc = "gcc"
        elif windows:
            a.cc = "x86_64-w64-mingw32-gcc"
        else:
            a.cc = "cc"

    apply_patches()
    OBJ.mkdir(parents=True, exist_ok=True)
    for o in OBJ.glob("*.o"):
        o.unlink()

    opt = ["-O0", "-g"] if a.debug else ["-O2", "-g"]
    # macOS cross builds (cibuildwheel sets ARCHFLAGS, e.g. "-arch x86_64")
    arch = os.environ.get("ARCHFLAGS", "").split() if sys.platform == "darwin" else []
    opt += arch
    cflags = [
        *opt, *([] if windows else ["-fPIC"]), "-fcommon", "-std=gnu99", "-w",
        # Windows (LLP64): an undeclared function returning a pointer is truncated to 32 bits
        *(["-Werror=implicit-function-declaration", "-Werror=int-conversion"] if windows else []),
        # old K&R code relies on implicit declarations
        "-Wno-implicit-function-declaration", "-Wno-int-conversion",
        "-Wno-incompatible-pointer-types", "-Wno-return-mismatch",
        "-fvisibility=default", "-U_FORTIFY_SOURCE", "-D_FORTIFY_SOURCE=0",
        f"-I{SRC}", f"-I{CSRC / 'include'}", "-include", str(CSRC / "force.h"),
        *DEFINES,
    ]
    if windows:
        # MinGW lacks <dlfcn.h>, <sys/wait.h>, <sys/resource.h>; HOME -> USERPROFILE
        # (csrc/win goes first: its X11/Xos.h replaces the vendored one's WIN32 branch)
        i = cflags.index(f"-I{CSRC / 'include'}")
        cflags[i:i] = [f"-I{CSRC / 'win'}"]
        cflags += ["-include", str(CSRC / "win" / "wincompat.h")]
    # some compilers do not know every -Wno flag; drop the unknown ones
    probe = subprocess.run([a.cc, "-Werror", "-Wno-return-mismatch", "-x", "c", "-c",
                            "-o", os.devnull, "-"], input="int x;", text=True,
                           capture_output=True)
    if probe.returncode != 0:
        cflags.remove("-Wno-return-mismatch")

    sources = sorted(SRC.glob("*.c"))
    errors = []
    with cf.ThreadPoolExecutor(a.jobs) as ex:
        for name, err in ex.map(lambda c: compile_one(a.cc, cflags, c), sources):
            if err:
                errors.append((name, err))
    if errors:
        for n, e in errors:
            print(f"--- {n}\n{e}", file=sys.stderr)
        sys.exit(f"{len(errors)} files failed to compile")

    libs = ["-lm", "-ldl"]
    if windows:
        out = ROOT / "pyxpp" / "_libxpp.dll"
        # no MinGW runtime DLLs needed next to the library (libgcc, winpthread)
        ldflags = ["-shared", "-Wl,--no-undefined", "-static-libgcc", "-static"]
        libs = ["-lm", "-lwinpthread"]     # clock_gettime()
    elif sys.platform == "darwin":
        out = ROOT / "pyxpp" / "_libxpp.dylib"
        ldflags = ["-dynamiclib", "-undefined", "error", *arch]
    else:
        out = ROOT / "pyxpp" / "_libxpp.so"
        ldflags = ["-shared", "-Wl,--no-undefined"]
    objs = sorted(str(o) for o in OBJ.glob("*.o"))
    tmp = out.with_name(out.name + ".tmp")
    cmd = [a.cc, *ldflags, "-o", str(tmp), *objs, *libs]
    r = subprocess.run(cmd, capture_output=True, text=True, errors="replace")
    if r.returncode != 0:
        print(r.stderr, file=sys.stderr)
        sys.exit("link failed")
    os.replace(tmp, out)      # in one step: a process loading the library never sees half a file
    print(f"built {out} ({out.stat().st_size // 1024} kB, {len(objs)} objects)")


if __name__ == "__main__":
    main()
