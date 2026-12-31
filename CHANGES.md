# pyauto-xpp: changes from pyxpp

This folder starts from pyxpp by Youngmin Park
(https://github.com/youngmp/pyxpp, GPL-2.0-or-later; copy in
`../resources/pyxpp`). The Python import name is still `pyxpp` for now.

## 2026-12-31 (v0.10.0): XPPAUT 8.6 of 29 December

- **XPP source: 8.6 of 29 Dec 2026** (from 8.5 of 15 Dec), merged three ways as before (base:
  the 15 Dec tarball; theirs: `resources/xppsrc8.6-2026-12-29.tgz`). 21 files changed; one
  conflict (`kinescope.c`: our `<stdlib.h>` kept, Bard's new `do_expose` declaration moved
  below the X11 includes). XPP reports 8.6.0.
- **Both dirs** (22/29 Dec): a run that starts a branch (a new start, a two-parameter curve
  from LP/HB/PD/TR, a switch at BP) is also made the other way, inside the same call. On by
  default, as in XPP. `bothdir=0/1` in `m.auto.numerics()` or any run;
  `m.auto.settings["bothdir"]`; `Diagram.branches()` splits a result into one Diagram per
  direction. **Behaviour change:** a run from scratch now returns both directions (more
  points, special points from both sides); code that made the second direction by hand gets
  duplicates (harmless) or should pass `bothdir=0`.
- **Rough starts** (29 Dec): a steady-state run first refines its starting state by Newton
  (from the initial conditions, else the end of the stored orbit, else after integrating);
  the initial conditions are left alone. `autoequil=0/1`.
- **Periodic runs find the period first** (29 Dec): a periodic run from scratch takes the
  period of the stored orbit as Initialconds > Periodic does and integrates one cycle from
  the maximum. `autoperiodic=0/1`; a run given `initial=` turns it off for that run (the
  orbit you pass is the start).
- **End-of-run notes** (22 Dec): XPP's "AUTO: ..." notes (why a run stopped, what to change,
  how the start was prepared) are in `Diagram.notes` and `m.auto.notes`.
- **Script verbs as methods** (22/29 Dec): `m.auto.steady(par, min, max)`,
  `m.auto.orbit(par, min, max)` (orbits from the orbit integrated last),
  `m.auto.periodic(hopf)`, `m.auto.twopar(point, param2)`, `m.auto.goto(par=value)` /
  `goto(branch=, pt=)`, mirroring `auto steady / orbit / periodic / twopar / goto`.
- Fix: a periodic (or other non-steady) run from scratch on top of an existing diagram sent
  an answer XPP never asked for (only steady starts ask "Destroy AUTO diagram?"); with
  `keep=False` the diagram is now reset first, with `keep=True` kept.
- Fix: `m.set(maxstor=N)` after loading changed only the number, not the storage, so a long
  run crashed the process; the storage is now resized.
- Speed: `m.auto.diagram` is cached until the next call into XPP (repeated reads, `solution()`,
  two-parameter runs: a run used to rebuild the diagram several times); the diagram is built
  with shared name maps, and the C side reads the points in order instead of walking the list
  from the head for each (O(n) instead of O(n^2)); `m.pars` / `m.ics` look names up in a dict
  (snapshot/restore were O(n^2) in the number of parameters); `Point.eigenvalues` sets only
  AUTO's parameters instead of snapshotting the whole model (2.8x); `m.rhs()` skips the
  answer/transcript machinery (`cobweb_data` about 8x faster). Results unchanged.
- Docs and examples: `examples/xpp86/` (Bard's lecar.ode with lecar-verbs.xps and
  lecar-orbit.xps, and `lecar_86.py`, the same steps from Python); usage guide section
  "AUTO V"; worked-examples Level 8 (`08_auto-in-xppaut-86.ipynb`, models 43-46). Tutorials
  updated: folds of orbits are `CF` since 8.5 (`p.type == "LP"` on orbits found nothing),
  hand-made second directions replaced by one Both-dirs run.
- Tests: 69 (5 new).

## 2026-12-17 (v0.9.1): v0.9.0 with its wheels

- v0.9.0's wheels were not published: two tests failed on the build machines. Fixed:
  `save_plot()` (and the SVG helpers in `pyxpp.plot`) give XPP an absolute path also on
  Windows with Python 3.9, where `Path.resolve()` leaves a file that does not exist yet
  relative; `save_plot("x.pdf")` also sets the dialog's ps(0)/pdf(1) field. The fold-of-orbits
  test accepts the extra CF labels AUTO may put near the end of a branch (Linux x86_64).
- Otherwise as v0.9.0 (below).

## 2026-12-17 (v0.9.0): XPPAUT 8.5 of 15 December

- **XPP source: 8.5 of 15 Dec 2026** (from 8.4 of 25 Nov), merged three ways as before (base:
  the 25 Nov tarball; pyauto-xpp's changes kept). New files: `macros.c`, `codim2.c`,
  `branchend.c`, `alleq.c`, `auto_syms.h`; `stdfix.h` left out as before. XPP reports 8.5.
- **Macros** (2 Dec): `#define N=50`, `$N`, `$(N-1)` in .ode files;
  `pyxpp.load(path, defines={"N": 80})` is XPP's `-D N=80`.
- **Gauss-Legendre** (2 Dec): Symplectic is the order-4 Gauss-Legendre method for any
  dimension. `meth="gl4"` (or "gauss-legendre", "symplectic"); `gl4tol=`, `gl4maxiter=` in
  `m.set()`.
- **All equilibria** (7 Dec): `m.all_equilibria(x=, y=, xlo=, ...)`: every equilibrium of a
  planar flow in the window (Sing pts > All 2D), sorted by x, each with eigenvalues.
  `Equilibrium.kind` is stable, saddle or unstable.
- **Codim-2 table and branch ends** (7 Dec): `m.auto.codim2()` returns XPP's table
  (`Codim2Point`): BT, CP, ZH, HH and GH points found on two-parameter fold and Hopf curves;
  and SNIC, HOM and LPO rows that say how a branch of periodic orbits ends.
  `m.auto.branch_ends()` gives only those. XPP finds the codim-2 points while it draws the
  two-parameter view, so `codim2()` draws the diagram once in that view.
- **Par2 Min / Par2 Max** (15 Dec): `m.auto.numerics(par2min=, par2max=)` (and
  `@ par2min, par2max`) stop a two-parameter curve; both are in `m.auto.settings`.
- **CF**: folds of periodic orbits are now labelled CF, as in XPP 8.5 (`Point.type`).
  `special("LP")` still gives every fold, so existing scripts work; `special("CF")` gives
  the folds of orbits only, and `Point.fold` is true at either. Code that tests
  `p.type == "LP"` on periodic points has to test "CF".
- **PDF** (10 Dec): `m.save_plot("fig.pdf")` saves XPP's graph as PDF (.ps and .svg work
  too). The new @ options `grid, xtick, ytick, tickfmt, labsize, ticksize, lw, lwa, cellx,
  celly` go through `m.set()`.
- Sliders (up to 18), the parameter box and the Grab table belong to XPP's windows; nothing to
  add headless (`m.auto.diagram.labeled()` is the grab table).
- Examples: `examples/xpp85/` holds the new example files from the 8.4/8.5 releases (lecar,
  wc, hh-grabtable, cable with macros, kepler and rigidbody for Gauss-Legendre, kuramoto,
  grid-pdf, cells-image, thick lines) with their .xps scripts for the X11 version.
- Build: no-op Xlib stubs for the calls 8.5 adds (`XMoveWindow`, `XUnmapWindow`,
  `XGet/SetWMNormalHints`, `XAllocNamedColor`, `XCheckMaskEvent`); `build_lib.py` can append
  code to an XPP file (`APPENDS`, used to read the static codim-2 table) and patches `alleq.c`
  to hand its roots to Python.
- Note: for a two-parameter run from a Hopf point, choose the second parameter
  (`m.auto.parameters("I", "gk")`) before the one-parameter run. Chosen afterwards, AUTO
  keeps the second parameter fixed (as in 8.4).
- Tests: 64 (8 new).

## 2026-11-29 (v0.8.1): the editor opens the books' files

- **"Open in editor" from the books' sites**: the editor opens XPP files, scripts and notebooks from
  Wilson-Cowan-Notebook, Isochrons-Notebook and Statistical Mechanics of Neuronal Dynamics (at its current
  and its new address), and fetches the files a notebook reads (the `.ode` files of `ode/`) next to it.
- Libraries for notebook outputs load with a private `define`, so they no longer clash with the code
  editor's loader ("Class extends value undefined" in some notebooks is gone).
- The installer also installs scipy and pandas (some notebooks need them).
- On phones the editor's start page fits the screen (a long install command no longer widens it).

## 2026-11-27 (v0.8.0): live widgets in the editor

- **Live Jupyter widgets** in the editor (runs and notebooks): sliders, drop-downs, buttons,
  plotly FigureWidgets and the tutorials' Explorers work as in Jupyter; moving a slider runs
  the Python callback, XPP recomputes, and the figures update. Third-party widget packages
  (e.g. ipyleaflet) load their browser code from jsDelivr.
- How: Jupyter's widget manager (@jupyter-widgets/html-manager 1.0.15, ipywidgets 8.1) and
  anywidget 0.11 are bundled for the page (`editor-widgets/`, built into
  `pyxpp/editor/widgets/`, third-party licences in THIRD-PARTY.md); `pyxpp serve` carries the
  Jupyter comm messages (`/comm`, and `/events`, a long poll for messages and callback output);
  the session's Python uses a comm of its own (`pyxpp/_worker.py`).
- The live widgets are for ipywidgets 8.1.x and anywidget 0.11.x: the installer pins these,
  the update notifier leaves them alone, and with other versions the editor shows widgets as
  pictures and says why (`/status` reports the versions).
- Widgets take the editor's theme (Jupyter's colour variables are mapped); Restart Python
  greys out the old widgets; notebooks keep widget outputs in Jupyter's format.
- Tests: 56 (two need ipywidgets and comm, one plotly; skipped without them).

## 2026-11-27 (v0.7.1): the interactive tutorials in the editor

- Editor: "Run in editor" on every tutorial notebook, also the 31 interactive ones (and the
  3 isochron notebooks). Their plotly figures are drawn as plotly charts (zoom, hover), an
  Explorer shows its figures, tables and labels; its sliders and clicks are not live (the
  editor runs code and does not keep widgets alive), so values are changed in code, e.g.
  `ex.set(i=0.5)`. Notebooks keep plotly figures in Jupyter's format. The tutorials' helper
  `xpptut.py` is put next to them when it is missing.
- pyxpp serve: `fig.show()` and displaying a figure or an ipywidgets widget send plotly
  figures and the widget's text to the page; IPython's `display()` works in the editor.
- Progress bars (tqdm) stay on one line, as in a terminal.
- Installer: adds tqdm, plotly, ipywidgets and anywidget (only when missing).
- Tests: 55 (one needs plotly and ipywidgets, skipped without them).

## 2026-11-27 (v0.7.0): the editor grows up: tabs, folders, a running-line arrow, notebooks

- **Editor** (https://zetaone.github.io/pyauto-xpp/editor/), laid out like a code editor:
  - **tabs**: several files open (● unsaved, × or middle-click closes), restored after a reload;
  - **explorer**: folders that fold, + File, + Folder, and a right-click menu (Open, Run,
    Rename, Delete, Copy path, Download); images open in a tab;
  - **Open folder…**: work in any folder of your home folder; pyxpp remembers it and the recent ones;
  - **while a run goes**: an orange ➜ on the line running now (also while XPP's C code is busy),
    a pulsing Stop, a spinner and a timer; afterwards a red ✖ on the line an error came from,
    and the traceback's "line N" is a link to it;
  - **Run cell** (Shift+Enter, cells start with `# %%`), Ctrl+Enter runs the selection;
  - **output panel**: a block per run (✓/✗, time, fold), figures enlarge and download;
    a **Python console** line (same session, the value of an expression is shown, history);
  - **notebooks (.ipynb)**: cells with their own editors, Markdown and equations rendered,
    outputs and figures under each cell, Run all, Restart & run all, + Code / + Text, move,
    delete, Clear outputs, Export .py; Save writes a normal notebook (outputs included);
    "Run in editor" links open the tutorials as notebooks;
  - draggable splitters, output on the right or below (Aa panel), a status bar.
- **pyxpp serve**: reports the running line and the error line (`/job`), a "cell" mode (IPython
  `%`/`!` lines do nothing, the last expression's value is printed), `/dirs`, `/workdir`
  (remembered in ~/.pyxpp), `/rename`, `/mkdir`, `.ipynb` files (up to 40 MB).
- Tests: 54.

## 2026-11-26 (v0.6.2): package updates are your choice

- Editor: when packages of pyauto-xpp's own environment (numpy, matplotlib, ...)
  have newer versions, a notifier in the corner lists them with a tick box
  each: **Update**, **Not now** (asked again next time the editor opens), or
  **Skip these versions** (asked again when newer ones come out).
  New server endpoints `/outdated` and `/upgrade`; only packages already in the
  environment that uv reports as outdated can be upgraded, and only in the
  installer's environment. pyauto-xpp itself keeps its own Update button.
- Installer, run again: pyauto-xpp is upgraded to the newest, other packages
  are installed only when missing (no silent upgrades); the server is left
  running when the version did not change (a run in the editor is not cut
  off) and restarted after an upgrade; an environment whose Python no longer
  runs is made again.
- Tests: 52.

## 2026-11-26 (v0.6.1): pyxpp serve stops a minute after the last editor tab

- `pyxpp serve` stops by itself 60 s after the last open editor tab is gone
  (each tab sends a heartbeat every 10 s from a worker, so a tab in the
  background still counts); never during a run, and not before any tab has
  connected. `--idle-exit SECONDS` changes it, `--idle-exit 0` turns it off.
  The editor's Start pyxpp brings it back.
- Editor: explains how to allow local network access when the browser keeps
  the page from reaching pyxpp; "Run in editor" links open a tutorial of the
  repository (`editor/?open=...`).
- Tests: 51.

## 2026-11-26 (v0.6.0): the editor on the project page, pyxpp serve

- **Editor** at https://zetaone.github.io/pyauto-xpp/editor/: write and run
  pyauto-xpp code in the browser while it runs on your own computer
  (examples, files in ~/pyxpp-work, output and figures, Stop, Restart).
- **Install from the page.** macOS and Linux: one line
  (`curl -LsSf https://zetaone.github.io/pyauto-xpp/editor/install.sh | sh`);
  Windows: `install-pyxpp.bat` or one PowerShell line. The installer finds out
  what the computer is and installs only what is missing: uv, a Python in its
  own folder (`~/.pyxpp/env`), the pyauto-xpp wheel for that machine and
  matplotlib; registers `pyxpp://` links (the page's "Start pyxpp" button) and
  starts the server. No administrator rights.
- **Updates from the page.** On connecting, the page compares the installed
  version with the project's wheel list and offers "Update to x.y.z"; the
  server upgrades its own environment (only pyauto-xpp, only from that list)
  and restarts.
- **`pyxpp serve`** (`pyxpp/serve.py`, standard library only): listens on
  127.0.0.1, accepts only the project page's origin and local Host names,
  runs code in a worker process per session (`pyxpp/_worker.py`; a crash in
  XPP does not stop the server), keeps files inside the work folder. It also
  serves the editor itself at http://127.0.0.1:8790/ for browsers that keep a
  secure page from talking to it.
- **`pyxpp` command** (also `python -m pyxpp`): serve, start, stop, status,
  register, unregister, uninstall, version.
- `pyxpp.__version__` is the installed version (it said 0.1.0).
- Tests: 50 (6 for the server).

## 2026-11-26 (v0.5.0): XPPAUT 8.4 of 25 Nov: maps

- **XPPAUT 8.4, Bard's source of 25 Nov 2026**, in `csrc/xppaut` (his changes
  since 23 Nov applied on top; `stdfix.h` replaced as before). New in it:
  - **Zero-change curves.** For a map (`meth=discrete`) the Nullcline command
    draws f(x,y) = x and g(x,y) = y, which cross at the fixed points.
    `m.nullclines()` returns them with no change.
  - **Stable manifolds of planar maps without the inverse** (`mapmanifold.c`,
    after England, Krauskopf & Osinga, SIAM J. Appl. Dyn. Syst. 3 (2004)
    161-190). XPP draws the manifold as an overlay; the new export
    `pyxpp_map_stable_manifold` (headless.c) returns the points instead, and
    `m.stable_manifold(near=..., x=, y=, box=, arclength=, init=, alpha=,
    dalpha=, delta=, maxpts=)` gives both branches, the saddle (polished by
    Newton's method with central differences, as in `mapview.c`), the stable
    multiplier and eigenvector, and why each branch stopped. Defaults are
    XPP's own settings (Numerics > stabLe manifold, `@ MFLEN=...`).
    `m.view_window()` (new export `pyxpp_view_get`) reads the 2D view.
  - **Cobweb** for 1D maps (Viewaxes > Cobweb). XPP only draws it, so
    `pyxpp.plot.cobweb(m)` draws the same picture with matplotlib and
    `pyxpp.plot.cobweb_data(m)` returns the graph of f, the orbit's
    staircase, and the fixed points with their multipliers.
  - Scripted keys go to the window they were sent to (the XQuartz fix);
    nothing changes headless. The key trace it added (`XPP_KEYDEBUG`) needs
    `XKeysymToString`, now stubbed in `csrc/nox11.c`.
- `m.auto.numerics(suppbp=1)`: AUTO's SuppBP field (Numerics), which
  suppresses the false branch points of boundary value runs.
- Tests: 44 (invariance of the Ikeda map's stable manifold, errors for flows
  and non-saddles, zero-change curves, cobweb fixed points).
- Tutorials: worked-example notebook `07_maps-cobwebs-and-stable-manifolds`
  (models 40-42, 18 checks); manual section "Phase plane" has the maps.

## 2026-11-23 (v0.4.0): XPPAUT 8.4

- **XPPAUT 8.4** (Bard's source of 23 Nov 2026, which includes his drops of
  19 and 21 Nov) replaces 8.2 in `csrc/xppaut`, with `stdfix.h` replaced and
  `sbml2xpp.c` left out as before.
  - New in 8.4: a scripting language for the X11 interface (`xpp_script.c`).
    It drives XPP's windows, which the headless library does not have, so
    Python remains the scripting language here.
    `XLookupKeysym` is stubbed in `csrc/nox11.c`, and Windows gets a stand-in
    `sys/select.h` (`csrc/win/sys/select.h`).
  - 21 Nov: the full **Lyapunov spectrum** by the QR method (`lyapunov.c`,
    Numerics > stocHast > Liapunov), with error bars, the sum checked against
    the divergence, and the Kaplan-Yorke dimension. The new
    `m.lyapunov_spectrum(n, time, transient, renorm, tol)` returns these as a
    dict. For Lorenz: 0.905, 0.000, -14.571, D_KY 2.062.
  - 23 Nov: a new AUTO start that **keeps the diagram** now numbers its labels
    and branch after the diagram's own, and keeps their restart data (a fix by
    the author of XPP Lab). `m.auto.run(..., keep=True)` uses it: XPP asks
    "Destroy AUTO diagram & files?" and `keep=True` answers no, so the first
    run's points can still be continued from. Also in this drop:
    - diagrams are saved with 17 digits;
    - the parameters are put back when AUTO stops at NaN or far outside
      Par min/max;
    - Windows `rename` is fixed.
  - Now in XPP itself, so dropped from `build_lib.py`: closing `fort.8` before
    it is renamed, and skipping a missing `fort.8` when appending.
- **Fixed: dialog fields whose name contains "="** (8.4's
  "Time(0=orbit)") could not be answered from a dict. `headless.c` now splits
  each assignment at the first "=" whose left side is a field name.
- Tests: 41 (Lyapunov spectrum of Lorenz; numbering after a kept diagram).

## 2026-11-17

- **AUTO from a given orbit.** `m.auto.run(param, start="periodic" | "bdry value"
  | "homoclinic" | "heteroclinic", initial=(t, U))` (or `initial=` a
  Trajectory) starts a run from scratch from the given solution instead of
  the data browser. XPP reads the starting orbit from its data storage at
  equally spaced rows and takes the period from the last time, so the data
  are resampled to equal steps if needed and shifted to start at t = 0.
  `m.load_data(t, U)` puts data into the browser on its own (new export
  `pyxpp_load_storage`; XPP computes the auxiliary columns).
- **Stored solutions.** `Point.solution` -> `(t, U)`: the solution AUTO stored
  for a labelled point (the `.s` file), on AUTO's mesh, t normalised to
  [0, 1]; `m.auto.solution(point, real_time=True)` multiplies by the period.
  Periodic orbits of delay equations come from XPP's in-memory store (new
  export `pyxpp_auto_solution`).
- **Double-precision final state.** `m.last_state()` -> `{"t": ..., var: ...}`
  from XPP's own integration state (`MyData`, `MyTime`), not the
  single-precision data browser (new export `pyxpp_last_state`).
- **Fixed: AUTO crashed the process for long meshes.** AUTO wrote each
  solution header in `.s`/fort.8 as `%5ld` fields with no separator; once the
  rows-per-solution count reached 10000 (NTST*NCOL*rows per mesh point, e.g.
  NTST >= 1249 with NCOL 4 for 2 variables) it ran into the previous field,
  the label was then never found on restart ("Restart label not found") and
  XPP read a NULL `FILE*` while appending the missing fort.8. The fields are
  now written `" %4ld"` (identical output below 10000; a `build_lib.py`
  patch, which now takes an optional expected match count). Also patched:
  `appendf`/`copyf` return on a missing file, and File > Import orbit refuses
  an orbit longer than MAXSTOR instead of overflowing the storage. Before a
  restart pyxpp checks the grabbed label is stored and raises `XPPError`
  otherwise; a "Restart label not found" from AUTO also raises `XPPError`.
- Tests for each (39 in all).

## 2026-11-16

- **Windows.** `build_lib.py` builds `pyxpp/_libxpp.dll` with MinGW-w64 gcc
  (natively, or `--target windows` to cross-compile from Linux); all tests
  pass under Wine with python.org CPython 3.11. Windows-only code lives in
  `csrc/win/` (missing POSIX headers; `wincompat.h`, force-included) and an
  `#ifdef _WIN32` block in `headless.c`: `HOME` falls back to `USERPROFILE`;
  XPP's terminal output is captured by redirecting its `stdout`/`stderr`
  streams inside the DLL (the DLL's C runtime is not Python's, so `dup2` from
  Python cannot do it); files XPP writes, and AUTO's scratch files, are opened
  in binary mode (AUTO seeks backwards in `fort.3`, which text mode breaks).
  `_lib.py` keeps each model's DLL copy in `%TEMP%\pyxpp-dll` and unloads and
  deletes it when the model is closed or freed.
- **Fixed: AUTO left `fort.8` open** and then renamed it (a file-descriptor
  leak on Linux; on Windows the rename fails and the next run from a labelled
  point crashed). It is now closed first (a `build_lib.py` patch).
- **XPPAUT 8.2** (Bard's source of 2026-11-15) replaces 8.1 in `csrc/xppaut`.
  New in 8.2 and working through pyxpp unchanged: AUTO continuation of
  equilibria *and periodic orbits of delay equations* (`dde_po.c`), with
  period-doubling and torus detection, and the DDE spectrum (`del_spec.c`).
  `stdfix.h` includes replaced by `<stdlib.h>` as before; `sbml2xpp.c` (a
  separate program) left out; five Xlib calls of the new surface view stubbed
  in `nox11.c`. The library is now replaced in one step when rebuilt.
- **Fixed: `meth=` in ModelBuilder.** XPP reads only the first letter of the
  method, so `dopri5` (and XPP Studio's `dormprince`) silently meant
  *discrete*. ModelBuilder now writes XPP's own name (`5dp`, `rungekutta`, ...)
  and rejects unknown names.
- **Fixed: a second `m.auto.run(start=...)`** after a diagram existed returned
  too few points or none (the old diagram is destroyed and the new points are
  numbered from 0).
- **Fixed: delay equations and dt.** Changing dt (or the delay) after loading
  did not resize XPP's store of past values, which silently broke the delay;
  now rebuilt as XPP's nUmerics dialog does. Volterra kernels likewise.
- **Fixed: Volterra kernels and parameters.** Changing a parameter left the
  kernel table at the old value (XPP re-evaluates only with AutoEval on, off
  by default); pyxpp now always re-evaluates kernels and function tables.
- **Fixed: `equilibrium()`** reported "not found" when Newton converged and the
  eigenvalues were computed but XPP's later eigenvector step failed.
- **Fixed: numpy numbers in ModelBuilder** were written as `np.float64(1.4)`,
  which XPP reads as 0.
- **Fixed (XPP bug, patched in build_lib.py): `@ newt_tol` and `@ jac_eps` in
  an .ode file** were overwritten by the 1e-3 defaults.
- `m.numerics`: `newt_tol` now shows Newton's tolerance (XPP's EVEC_ERR) and
  the new key `jac_eps` the Jacobian step (NEWT_ERR); before, `newt_tol`
  showed the Jacobian step and `evec_tol` the tolerance.
- Seven regression tests added (30 in all).
- **Delay-equation history:** `m.history(x=1.2)` or `m.history(x="formula in t")`
  sets the past (and x(0) to its value at t = 0). A variable without a history
  of its own (none in the file, none given) now has a constant past equal to
  its initial value, so `init x=1.2` / `run(x=1.2)` mean x has always been
  1.2; XPP itself uses a past of 0 there, which silently gave wrong runs.
  `m.has_delays`, `m.calc(expr, t=0)` added.
- **`m.equilibrium()` on a delay equation** returns the rightmost roots of
  the characteristic equation (XPP 8.2's delay spectrum; `nroots=`, default
  12), not the n eigenvalues of a wrong Jacobian.
- **AUTO points: `p.multipliers`** is what AUTO stores (exp(lambda) at an
  equilibrium of a flow, the eigenvalues at a fixed point of a map, Floquet
  multipliers on a periodic orbit). **`p.eigenvalues`** now gives the
  eigenvalues lambda of an equilibrium (computed by XPP at the point); on a
  periodic orbit it raises AttributeError pointing to `.multipliers`.
  (Before, `p.eigenvalues` silently held the multipliers.)
- **`m.auto.run`** raises an XPPError naming the menu when XPP opened a menu
  that got no answer (e.g. extending a periodic branch without
  `choice="extend"`), instead of returning an empty diagram.
- **Two-parameter runs** use epsl = epsu = `Auto.two_par_tol` (1e-7) unless
  given, and restore AUTO's settings afterwards: with AUTO's 1e-4 the
  FitzHugh-Nagumo Hopf curve was off by up to 1.7e-4, now 7e-6 (median 5e-10).
- Five more tests (35 in all).

## 2026-11-14

- AUTO's parameter list (at most 8): asking for a second parameter that is
  not in it, after a diagram exists, used to swap it into the last slot, so
  a grabbed point started the new parameter at another one's value (the
  continuation failed at once). Now a clear XPPError says to include it with
  `m.auto.parameters(...)` before the first run.
- **`Auto.lyapunov(point)` fixed**: it looked the point up by its position
  in AUTO's current diagram, so after `reset()` and another run it used a
  different point (FitzHugh-Nagumo gave l1 = 19 instead of 0.97). Each Point
  now keeps AUTO's full parameter vector and state (`raw_par`, `raw_ubar`)
  and l1 is computed from those (new export `pyxpp_hopf_l1`). Test added.
- XPP's messages on **stderr** (e.g. the out-of-bounds table) now go to
  `m.log` too, instead of leaking into notebooks and terminals.
- Known XPP/AUTO hang: on Wilson-Cowan's sharp folds of equilibria AUTO never
  returns (ignores nmax) when dsmax >= 0.05; dsmax = 0.01 passes. Keep AUTO
  steps small on models with sharp folds.
- **No more leftover temporary folders.** A model's private copy of the
  library (4.5 MB) is deleted as soon as it is loaded (POSIX keeps it
  usable), and a temporary working folder (no `workdir=`) is removed when
  the model is freed or Python exits. Before this, every model left a
  `/tmp/pyxpp_*` folder behind: 2600 of them, 12 GB, had piled up.
- **XPP bug patched (build_lib.py):** nUmerics > stocHast > 2D-hist wrote past
  its buffer when nbins1*nbins2 >= MAXSTOR (the default 100 x 100 with
  maxstor 5000): `twod_hist()` caps the allocation, `two_d_hist()` does not.
  Now XPP's own message "Too many bins" instead of a crash. Present in
  XPP 8.1 itself (worth reporting upstream).
- **Vector fields computed by XPP**: `m.rhs(point)` (XPP's right-hand side
  at a point, new C export `pyxpp_rhs`), `m.vector_field(x, y, window, grid)`
  (that on a mesh, no integration), `m.direction_field(..., scaled=)` (XPP's
  own Dir.field routine with output to a file instead of the screen, new
  export `pyxpp_dirfield`: XPP's arrows, Direct or Scaled). Test added.
- **`Run`** (`pyxpp/run.py`): run conditions as data (numerics, method and
  its settings, parameters, initial conditions, other @ options, start from
  the initial conditions or the last run). `m.run(Run(...))` and
  `m.run_many([...])` apply it for that run only; `m.run(..., keep=False)`
  does the same for keyword settings; `m.using(...)` for a block of runs;
  `m.snapshot()` / `m.restore()`; results carry `.run`; `Run.save/load` (JSON),
  `Run.from_model(m)`. Plain `m.run(**settings)` still keeps its settings.
  Test added (21 pass); usage guide section "Run conditions as data".
- `ModelBuilder(name, outdir=...)`: one folder for the .ode file and XPP's
  working folder (created if missing). `write()` creates missing folders.

## 2026-11-13 (later)

- **XPPAUT 8.1 source of 13 November** (`../resources/xppsrc11_13.tgz`):
  21 files (window-manager close button on every window, bevelled buttons,
  an X error handler, "OK"/"Close" labels; the integrator checks for Esc
  and draws its progress bar about 50 times a second instead of at every
  output point). `csrc/nox11.c` gained `XQueryColor`, `XDrawSegments`,
  `XSetErrorHandler`, `XGetErrorText`. Headless results are identical and
  the speed is the same (the check is a stub here).
- Buttons for 8.1 features that were missing: Initialconds > Periodic;
  Averaging > Isostable, Floquet rho, B correction, H2.
- `Auto.lyapunov(point)`: first Lyapunov coefficient and frequency at a
  Hopf point (8.1's `hopf_l1.c`, new C export `pyxpp_diag_l1`).
  `Auto.gh_points(curve)`: GH (Bautin) points on a two-parameter Hopf curve
  (XPP finds them only while drawing the AUTO window).
- Usage guide: 8.1 periodic start and phase reduction, Lyapunov/GH with a
  check, a section on the XPP versions.
- pyxpp's tests: 20 passed.

## 2026-11-13

- **XPPAUT 8.1 update** (`../resources/update_xppsrc8.1.tgz`, Bard
  Ermentrout, 13 November 2026). Nine files replaced, `stdfix.h` again
  replaced by `<stdlib.h>`:
  - `browse.c`, `browse.h`, `histogram.c`: new `get_browser_rows()`. The
    Fourier transform and histograms use the length of the data shown in
    the browser, not of the stored solution, so they work on the adjoint,
    the H function and other data sets.
  - `arrayplot.c`: the array plot's time range starts at `TRANS` and steps
    by `nout*dt`.
  - `scrngif.c`, `scrngif.h`, `kinescope.c`, `aniparse.c`, `arrayplot.c`:
    every GIF is GIF89a and carries the file name, parameters, date,
    numerics and a note on its contents (a GIF comment, and plain text after
    the end marker).
  - `Makefile`: version 8.1, `extras` and `srconly` targets.
- `build_lib.py`: version 8.1.1 (`MYSTR2=1`), as in Bard's Makefile.
- `Auto.reset()` answers XPP's "destroy?" question only when there is a
  diagram (XPP does not ask otherwise; the unused answer gave a warning).
- AUTO example: `../rungs/AUTO/hh/hh_auto.py` (Hodgkin-Huxley, 49 starts).
- Found while writing the usage guide (`docs/usage/`):
  - `workdir=` given as a relative path failed (XPP changes into it before
    opening its log); it is now made absolute.
  - `m.data` read the stored solution only. It now reads XPP's data browser
    (8.1's `get_browser_rows()`), so a histogram, a Fourier transform, the
    adjoint, H and the Monte-Carlo mean/variance come back as data.
  - Menus whose entries are written "k: name" (File > Get par set, tables)
    accept the name; a wrong menu answer lists the entries.
- `docs/usage/USAGE.mdx`: usage guide, every example run by
  `docs/usage/build_usage.py`.
- pyxpp's tests: 20 passed.

## 2026-11-11

- **XPPAUT 8.1.** `csrc/xppaut/` is Bard Ermentrout's 8.1 source
  (`../resources/new_source_xpp8p1src.tgz`) in place of 8.0, with these
  changes:
  - `#include "stdfix.h"` replaced by `#include <stdlib.h>` in every file,
    and `stdfix.h` removed (it declares libc functions without prototypes;
    the same choice as in XPPAUT-Web).
  - `sbml2xpp.c` removed (a separate converter program that needs libsbml).
  - The macOS `._*` files from the archive removed.
  - pyxpp's source patches (`build_lib.py`) all still apply unchanged.
- `build_lib.py`: version string 8.1; compiler messages decoded with
  `errors="replace"` (8.1 has non-UTF-8 bytes in messages).
- pyxpp's tests: 20 passed with 8.1.
- **New: `pyxpp/builder.py`**, `ModelBuilder`: writes an .ode file
  statement by statement from Python (par, init, number, !, functions, fixed
  quantities, odes, maps, volterra, aux, DAE `0=` and `solv`, markov,
  wiener, tables, special, global events, boundary conditions, export,
  only, `%[..]` blocks, @ options, `set`, tutorial `"` lines, notes after
  `done`, and `raw()` for anything else). Checked against the 214 .ode
  files of the XPPAUT-Web site: see `../scripts/builder-check/REPORT.md`.

## Known problems

- `help/odes/front.ode` makes XPP segfault in about half of the runs (the
  original file as well as the rebuilt one), inside the library.
