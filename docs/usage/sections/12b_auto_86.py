# %% [markdown]
# ## AUTO V: what XPPAUT 8.6 changed (Both dirs, rough starts, orbits, notes)
#
# XPPAUT 8.6 (22 December 2026, updated 29 December) changes how AUTO starts a
# branch. pyauto-xpp follows XPP's defaults, so scripts written for 8.5 can give
# more points than before; each change can be switched off.
#
# | XPP 8.6 | default | pyauto-xpp |
# |---|---|---|
# | **Both dirs**: a run that starts a branch is also made the other way | on | `bothdir=0/1` in `m.auto.numerics()` or any run; `d.branches()` splits the result |
# | a steady-state run first refines its start by Newton | on | `autoequil=0/1` |
# | a periodic run first finds the period of the stored orbit | on | `autoperiodic=0/1`; off for that run when you pass `initial=` |
# | script lines `auto steady`, `orbit`, `periodic`, `twopar`, `goto` | | `m.auto.steady()`, `orbit()`, `periodic()`, `twopar()`, `goto()` |
# | a note after each run: why it stopped, what to change | | `Diagram.notes`, `m.auto.notes` |
#
# Numerics given to a run stay set afterwards (as in XPP's dialog): after
# `bothdir=0` Both dirs stays off until you turn it on again.
#
# **One call, the whole branch.** Bard's Morris-Lecar example for 8.6, started
# from a state that is not at rest at all.

# %%
import numpy as np
import matplotlib.pyplot as plt
from pathlib import Path
import pyxpp

PKG = Path(pyxpp.__file__).resolve().parents[1]
m = pyxpp.load(PKG / "examples" / "xpp86" / "lecar.ode")
print({k: m.auto.settings[k] for k in ("bothdir", "autoequil", "autoperiodic")})

m.set(iapp=0.05, v=0.1, w=0.3)            # not a rest state, and nothing integrated first
d = m.auto.steady("iapp", -0.2, 0.5)      # = m.auto.run("iapp", start="steady", parmin=-0.2, parmax=0.5)
print(d)
for n in d.notes:
    print("AUTO:", n)
print("directions:", len(d.branches()), " special points:", [(p.type, round(p.x, 5)) for p in d.labeled()])

# %% [markdown]
# **Periodic orbits from any integrated orbit.** Before 8.6 the stored orbit had
# to be exactly one period. Now XPP finds the period first. `append=True` adds
# the orbits to the diagram above; `branch_ends()` says how the branch ends.

# %%
m.set(iapp=0.15)
m.run(); m.run_last(); m.run_last()       # 90 time units: about nine periods, not a whole number
po = m.auto.orbit("iapp", -0.2, 0.5, append=True)
for n in po.notes:
    print("AUTO:", n)
print("folds of orbits (CF):", [round(p.x, 5) for p in po.special("CF")])
print("branch ends:", [(e.type, round(e.value, 6)) for e in m.auto.branch_ends()])

fig, ax = plt.subplots(figsize=(7, 4.2))
for b in d.branches():
    x = np.array([p.x for p in b]); v = np.array([p.u0["v"] for p in b]); st = np.array([p.stable for p in b])
    ax.plot(x, np.where(st, v, np.nan), "r-", lw=2.5)
    ax.plot(x, np.where(~st, v, np.nan), "k-", lw=1)
for b in po.branches():
    st = np.array([p.stable for p in b])
    for f in ("umax", "umin"):
        y = np.array([getattr(p, f)["v"] for p in b])
        ax.plot(np.array([p.x for p in b])[st], y[st], "go", ms=2)
        ax.plot(np.array([p.x for p in b])[~st], y[~st], "bo", ms=2, mfc="none")
ax.set(xlim=(-0.1, 0.35), xlabel="iapp", ylabel="v", title="steady() and orbit(): two calls")
fig.tight_layout(); fig.savefig(FIG / "lecar86.png", dpi=100)

# %% [markdown]
# **Two parameters and goto.** `twopar(point, param2)` is `auto twopar`:
# through a fold, Hopf, PD or TR point, both ways, stopped by Par2 Min/Max.
# `goto(iapp=0.08)` and `goto(branch=1, pt=25)` grab points as `auto goto` does.

# %%
m2 = pyxpp.load(PKG / "examples" / "xpp86" / "lecar.ode")
m2.auto.parameters("iapp", "v1", "phi", "gca", "gk")   # v1 must be one of AUTO's parameters
m2.run(); m2.run_last()
r = m2.auto.steady("iapp", -0.2, 0.5)
lp = min(r.special("LP"), key=lambda p: p.x)
c = m2.auto.twopar(lp, "v1", par2min=-0.05, par2max=0.05, nmax=400)
for n in c.notes:
    print("AUTO:", n)
print("v1 from", round(min(p.par["v1"] for p in c), 5), "to", round(max(p.par["v1"] for p in c), 5))
p = m2.auto.goto(iapp=0.08)
print(f"goto(iapp=0.08) -> branch {p.branch}, point {p.pt}, iapp = {p.x:.5f}")

# %% [markdown]
# **The old behaviour.** `bothdir=0`, `autoequil=0`, `autoperiodic=0` give 8.5's
# runs back. Without the Newton step this start fails at once, and the note
# says so:

# %%
m.auto.numerics(bothdir=0, autoequil=0, autoperiodic=0)
m.set(iapp=0.05, v=0.1, w=0.3)
d0 = m.auto.steady("iapp", -0.2, 0.5)
print(len(d0), "points;", d0.notes)
m.auto.numerics(bothdir=1, autoequil=1, autoperiodic=1)
