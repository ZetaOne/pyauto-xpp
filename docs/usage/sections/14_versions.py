# %% [markdown]
# ## The XPP inside: versions and what each source drop changed
#
# The package carries Bard Ermentrout's XPPAUT 8.6 source (29 Dec 2026, `csrc/xppaut/`),
# updated as new drops arrive; `CHANGES.md` lists each one. The version XPP
# reports is in the log.

# %%
import time
from pathlib import Path
import pyxpp

PKG = Path(pyxpp.__file__).resolve().parents[1]   # the pyauto-xpp folder (examples/lecar.ode is in it)

m = pyxpp.load(PKG / "examples" / "lecar.ode")
print(next(l for l in m.log.splitlines() if "XPPAUT" in l).strip())

# %% [markdown]
# | source | what changed | in pyauto-xpp |
# |---|---|---|
# | 8.1 (11 Nov 2026) | Initialconds > Periodic; phase reduction in Averaging (isostable I, Floquet rho, B correction, H2); subcritical Hopf curves and GH points in AUTO | `buttons.initialconds.periodic`, `buttons.numerics.averaging.isostable` / `floquet_rho` / `b_correction` / `h2` (section "Analysis tools"); `auto.lyapunov(point)` and `auto.gh_points(curve)` (section "AUTO II": XPP finds GH points while drawing, so headless they are found in Python the same way) |
# | update (13 Nov 2026) | every GIF carries the model, parameters, numerics and a note; Fourier and histograms work on whatever the data browser shows (`get_browser_rows`) | `m.data` reads the browser, so the histogram, Fourier, adjoint, H come back as data (section "Analysis tools") |
# | 8.2 (15 Nov 2026) | AUTO for delay equations: equilibria and periodic orbits (`dde_po.c`), with period-doubling and torus detection and two-parameter curves; the characteristic roots of delay equations (`del_spec.c`); a rotatable surface view | `m.auto.run` works on delay equations unchanged; `m.equilibrium()` returns the rightmost characteristic roots; `m.history()` |
# | 8.4 (19 Nov 2026) | a scripting language for the X11 interface (`xpp_script.c`: `set`, `keys`, `autokeys`, `ans`, `auto goto`, loops, `shot`), run with `-script FILE` | it drives XPP's windows, which a headless library does not have: Python is the scripting language here; nothing changes |
# | update (21 Nov 2026) | the full Lyapunov spectrum by the QR method (`lyapunov.c`, Numerics > stocHast > Liapunov): double precision, its own adaptive Dormand-Prince integrator (so independent of Dt and the method), error bars, the sum against the divergence of the flow, the Kaplan-Yorke dimension; recording scripts (File > recOrd script) | `m.lyapunov_spectrum()`, or `buttons.numerics.stochast.liapunov({...})` with the dialog's fields |
# | update (23 Nov 2026) | AUTO: a new start that keeps the diagram numbers its labels and branch after the diagram's own and keeps their restart data (a fix by the author of XPP Lab); fort.8 closed before it is renamed; a missing restart file is skipped; diagrams saved with 17 digits; the model's parameters put back when AUTO stops at NaN or far outside Par min/max | `m.auto.run(..., keep=True)` keeps the diagram on a new start; two of pyauto-xpp's own patches (closing fort.8, appending a missing fort.8) are now in XPP itself and were dropped |
# | update (25 Nov 2026) | maps: Viewaxes > Cobweb for 1D maps; the Nullcline command draws the zero-change curves f = x, g = y of a planar map; Sing pts on a saddle of a planar map computes its stable manifold without the inverse (`mapmanifold.c`, England, Krauskopf & Osinga 2004; Numerics > stabLe manifold, `@ MFLEN=...`); scripted keys go to the window they were sent to (XQuartz) | `m.nullclines()` returns the zero-change curves unchanged; `m.stable_manifold(near=...)` returns both branches; `pyxpp.plot.cobweb(m)` and `cobweb_data(m)` |
# | update (2 Dec 2026) | load-time macros: `#define N=50` in the file, `$N` and `$(N-1)` in any line, `-D N=80` on the command line; Numerics > Method > Symplectic is now the Gauss-Legendre method of order 4 for any dimension (`GL4 tolerance`, `GL4 max iter`) | `pyxpp.load(path, defines={"N": 80})`; `m.set(meth="gl4", gl4tol=1e-12, gl4maxiter=50)` ("symplectic" still works) |
# | 8.5 (7 Dec 2026) | up to 18 sliders (`@ S1..S18`, `SLIDEEQ`, `SLIDEALL`, ...); Sing pts > All 2D: every equilibrium of a planar flow in the window (`alleq.c`); AUTO's codim-2 table (File > codiM-2 table: BT, CP, ZH, HH, GH) and how a branch of periodic orbits ends (SNIC, homoclinic, or a long-period orbit LPO); line widths `@ lw`, `lwa` | sliders are GUI only; `m.all_equilibria()` (with `.kind` stable, saddle or unstable); `m.auto.codim2()` and `m.auto.branch_ends()`; `lw`, `lwa` through `m.set()` |
# | update (9-10 Dec 2026) | a parameter box on the graph; PDF output (a file name ending in .pdf in Graphic stuff > Postscript); grid lines and ticks: `@ grid, xtick, ytick, tickfmt, labsize, ticksize`; images of cells `@ cellx, celly` | `m.save_plot("fig.pdf")` (or .ps, .svg); the options through `m.set()` |
# | update (15 Dec 2026) | AUTO: Par2 Min and Par2 Max stop a two-parameter curve (`@ par2min, par2max`); the Grab table lists every labelled point; folds of periodic orbits are labelled CF | `m.auto.numerics(par2min=30, par2max=42)`, `m.auto.settings["par2min"]`; `Point.type == "CF"` (`special("LP")` still gives every fold, `special("CF")` the folds of orbits, `Point.fold` either); the grab table is `m.auto.diagram.labeled()` |
# | 8.6 (22 Dec 2026) | AUTO: a hint line in Numerics, and after each run a note on why it stopped and what to change ("AUTO: ..." in the output); Both dirs (last Numerics field): a run that starts a branch is also made the other way; script lines `auto open, steady, periodic, twopar, xaxis, yaxis`, `auto goto par=value`, `auto goto br N pt M`; `@ iad, mxbf, iid, itmx, itnw, nwtn, iads, suppbp, bothdir, dialoghints` | `Diagram.notes` / `m.auto.notes`; `bothdir=` in `m.auto.numerics()` and runs, `m.auto.settings["bothdir"]`, `Diagram.branches()`; `m.auto.steady()`, `periodic()`, `twopar()`, `goto()` (section "AUTO V") |
# | update (29 Dec 2026) | Both dirs on by default; a steady-state run first refines its start by Newton (`@ autoequil`); a periodic run first finds the period of the stored orbit (`@ autoperiodic`); script line `auto orbit`; the calculator's `ans`; Par2 Min/Max also for delay equations | `autoequil=`, `autoperiodic=` (off for a run given `initial=`); `m.auto.orbit()` |
# | 13 Nov 2026, later | window-manager close button on every window, bevelled buttons, an X error handler, "OK"/"Close" labels; the integrator draws its progress bar and checks for Esc about 50 times a second instead of at every output point | no window, so nothing to see; results identical; same speed (below) |
#
# **The integrator change, timed.** In the X11 GUI each progress/Esc check
# flushes the X connection, so checking 50 times a second instead of at
# every stored point speeds up long runs there. Headless the check is a
# stub, so the speed is the same; the numbers are identical.

# %%
for label, kw in (("rk4, dt = 0.05, every step stored", dict(meth="rk4", dt=0.05, nout=1)),
                  ("rk4, dt = 0.05, every 20th step stored", dict(meth="rk4", dt=0.05, nout=20))):
    best = min((lambda t0: (m.run(iapp=0.1, total=10000, v=-0.3, w=0, **kw), time.perf_counter() - t0)[1])(time.perf_counter())
               for _ in range(3))
    print(f"{label:40s} {best * 1000:6.0f} ms for {len(m.data):6d} rows, v at t = 10000: {m.data['v'][-1]:.7f}")
