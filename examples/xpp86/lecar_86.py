"""
The two XPPAUT 8.6 scripts of this folder (lecar-verbs.xps, lecar-orbit.xps), step by step
from Python with pyauto-xpp.  Run:  python lecar_86.py   (writes lecar_86.png)

    lecar-orbit.xps                          Python
    set iapp=0.05;v=0.1;w=0.3                m.set(iapp=0.05, v=0.1, w=0.3)
    auto steady iapp -0.2 0.5                m.auto.steady("iapp", -0.2, 0.5)
    set iapp=0.15;suppbp=1 / keys i g i l..  m.set(iapp=0.15); m.run(); m.run_last() ...
    auto orbit iapp -0.2 0.5 append          m.auto.orbit("iapp", -0.2, 0.5, append=True)
    (the script also sets suppbp=1; that turns off AUTO's Floquet multipliers too (ISP=0),
     so the orbits would have no stability: left out here)

    lecar-verbs.xps
    auto periodic HB 1                       m.auto.periodic()            (the first HB)
    ans Par2 Min=-0.05|Par2 Max=0.05         par2min=-0.05, par2max=0.05
    auto twopar LP 1 v1                      m.auto.twopar(lp, "v1", ...)
    auto goto iapp=0.08                      m.auto.goto(iapp=0.08)
"""
from pathlib import Path

import matplotlib.pyplot as plt
import numpy as np

import pyxpp

HERE = Path(__file__).resolve().parent


def curves(ax, d, y="v", periodic=False):
    for b in d.branches():
        x = np.array([p.x for p in b])
        st = np.array([p.stable for p in b])
        if periodic:
            for f in ("umax", "umin"):
                u = np.array([getattr(p, f)[y] for p in b])
                ax.plot(x[st], u[st], "o", color="tab:green", ms=2)
                ax.plot(x[~st], u[~st], "o", color="tab:blue", ms=2, mfc="none")
        else:
            u = np.array([p.u0[y] for p in b])
            ax.plot(x, np.where(st, u, np.nan), "-", color="tab:red", lw=2.5)
            ax.plot(x, np.where(~st, u, np.nan), "-", color="k", lw=1)


# ---- lecar-orbit.xps: a rough start, then orbits from an integrated orbit
m = pyxpp.load(HERE / "lecar.ode")
m.auto.parameters("iapp", "v1", "phi", "gca", "gk")
m.set(iapp=0.05, v=0.1, w=0.3)                      # not a rest state; nothing integrated
rest = m.auto.steady("iapp", -0.2, 0.5)             # Newton first, then both ways: LP, LP, HB
print("steady:", [(p.type, round(p.x, 5)) for p in rest.labeled() if p.type in ("LP", "HB")])
for n in rest.notes:
    print("  AUTO:", n)

m.set(iapp=0.15)
m.run(); m.run_last(); m.run_last(); m.run_last()   # several stretches of 30: not one period
po = m.auto.orbit("iapp", -0.2, 0.5, append=True)
print("orbit: CF at", sorted({round(p.x, 5) for p in po.special("CF")}))
for n in po.notes:
    print("  AUTO:", n)
print("branch ends:", [(e.type, round(e.value, 6)) for e in m.auto.branch_ends()])

# ---- lecar-verbs.xps: periodic orbits from the Hopf point, the fold curve in (iapp, v1)
m2 = pyxpp.load(HERE / "lecar.ode")
m2.auto.parameters("iapp", "v1", "phi", "gca", "gk")
m2.run(); m2.run_last()                             # settle at rest
r2 = m2.auto.steady("iapp", -0.2, 0.5)
hbo = m2.auto.periodic(nmax=400)                    # auto periodic HB 1
lp = min(r2.special("LP"), key=lambda p: p.x)
fold = m2.auto.twopar(lp, "v1", par2min=-0.05, par2max=0.05, nmax=400)
for n in fold.notes:
    print("  AUTO:", n)
g = m2.auto.goto(iapp=0.08)
print(f"goto(iapp=0.08): branch {g.branch}, point {g.pt}, iapp = {g.x:.5f}")

fig, axs = plt.subplots(1, 2, figsize=(12, 4.5))
curves(axs[0], rest)
curves(axs[0], po, periodic=True)
axs[0].set(xlim=(-0.1, 0.35), ylim=(-0.5, 0.45), xlabel="iapp", ylabel="v",
           title="auto steady + auto orbit (lecar-orbit.xps)")
for b in fold.branches():
    axs[1].plot([p.x for p in b], [p.par["v1"] for p in b], "-", color="tab:blue", lw=2)
axs[1].plot(lp.x, lp.par["v1"], "ks")
axs[1].set(xlabel="iapp", ylabel="v1", title="auto twopar LP 1 v1, Par2 in [-0.05, 0.05]")
fig.tight_layout()
fig.savefig(HERE / "lecar_86.png", dpi=110)
print("wrote", HERE / "lecar_86.png")
