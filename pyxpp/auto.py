"""
AUTO from Python.  Every AUTO-window button is in `m.auto.buttons`; this
module adds a direct API on top:

    a = m.auto
    a.numerics(ds=0.01, dsmax=0.05, nmax=500, parmin=-0.2, parmax=0.5)
    br = a.run(param="iapp", start="steady")          # steady-state branch
    hb = a.diagram.special("HB")[0]
    po = a.run(grab=hb.label, choice="periodic")      # periodic orbits from the Hopf
    a.diagram.plot(y="v")                             # matplotlib

Point types follow XPP's labels: EP, BP, LP, HB, PD, TR, UZ, MX (and '' for
ordinary points).  Stability: AUTO stores it in the sign of the point
number; `Point.stable` decodes it.
"""
import ctypes
from dataclasses import dataclass, field

import numpy as np

from . import buttons as _buttons
from ._lib import XPPError

_NUMERICS = {  # python name -> AutoNum dialog field
    "ntst": "Ntst", "nmax": "Nmax", "npr": "NPr", "ds": "Ds", "dsmin": "Dsmin",
    "ncol": "Ncol", "epsl": "EPSL", "dsmax": "Dsmax", "parmin": "Par Min",
    "parmax": "Par Max", "normmin": "Norm Min", "normmax": "Norm Max",
    "epsu": "EPSU", "epss": "EPSS", "iad": "IAD", "mxbf": "MXBF", "iid": "IID",
    "itmx": "ITMX", "itnw": "ITNW", "nwtn": "NWTN", "iads": "IADS", "suppbp": "SuppBP",
    # XPPAUT 8.5 (15 Dec): bounds of the second parameter of a two-parameter run
    "par2min": "Par2 Min", "par2max": "Par2 Max",
}
_PLOTS = {"hi": "h", "norm": "n", "hi-lo": "i", "hilo": "i", "period": "p",
          "two_par": "t", "twopar": "t", "frequency": "r", "average": "a"}


class CIDict(dict):
    """dict with case-insensitive string keys (XPP upper-cases names)"""

    def __init__(self, *a, **kw):
        super().__init__(*a, **kw)
        self._lower = {k.lower(): k for k in self}

    def __getitem__(self, k):
        return super().__getitem__(self._lower.get(str(k).lower(), k))

    def get(self, k, default=None):
        try:
            return self[k]
        except KeyError:
            return default

    def __contains__(self, k):
        return str(k).lower() in self._lower


def bif_type(itp):
    i = int(itp) % 10 if itp >= 0 else -((-int(itp)) % 10)
    return {1: "BP", 6: "BP", 2: "LP", 5: "LP", 3: "HB", -4: "UZ", 7: "PD",
            8: "TR", 9: "EP", -9: "MX"}.get(i, "")


@dataclass
class Codim2Point:
    """A row of XPP's codim-2 table (XPPAUT 8.5)."""
    type: str           # BT, CP, ZH, HH, GH; or SNIC, HOM, LPO for the end of a branch of orbits
    curve: object       # "LP" or "HB": the two-parameter curve it was found on (None for branch ends)
    param: str          # first parameter and its value
    value: float
    param2: object      # second parameter and its value (None for branch ends)
    value2: object
    period: object      # branch ends: the period of the last orbit
    branch: object      # branch ends: AUTO's branch number and the label of the point
    label: object
    par: dict = field(repr=False)            # AUTO's parameters there
    u: dict = field(repr=False)              # the equilibrium (or saddle) there
    eigenvalues: str = field(repr=False)     # XPP's text: eigenvalues, or a note for SNIC/LPO


@dataclass
class Point:
    """One point of the bifurcation diagram."""
    index: int          # position in the diagram list
    branch: int         # AUTO branch number (negative = periodic)
    pt: int             # AUTO point number (sign = stability)
    itp: int            # AUTO type code
    label: int          # 0 if unlabeled
    par: dict           # AUTO parameters at this point
    icp1: str           # main continuation parameter
    icp2: str           # second parameter (two-parameter runs)
    two_par: bool
    norm: float
    period: float
    u0: dict            # state (equilibrium, or orbit start)
    umax: dict          # max over the orbit (= u0 for equilibria)
    umin: dict          # min over the orbit
    ubar: dict          # orbit average
    multipliers: np.ndarray = field(repr=False)   # what AUTO stores (see eigenvalues)
    stable_override: object = field(default=None, repr=False)
    raw_par: np.ndarray = field(default=None, repr=False)    # AUTO's full parameter vector (20)
    raw_ubar: np.ndarray = field(default=None, repr=False)   # the state (equilibrium) as AUTO stores it
    _model: object = field(default=None, repr=False, compare=False)
    _eig: object = field(default=None, repr=False, compare=False)

    @property
    def eigenvalues(self):
        """Eigenvalues of the equilibrium at this point.

        AUTO itself stores multipliers (`.multipliers`): exp(lambda) for an
        equilibrium of a differential equation, the eigenvalues themselves for
        a fixed point of a map, the Floquet multipliers on a periodic orbit.
        Here, for an equilibrium of a flow (ODE or delay equation), the
        eigenvalues lambda are computed by XPP at the point's state and
        parameters (for a delay equation: the rightmost characteristic roots).
        On a periodic orbit there are no eigenvalues: use `.multipliers`."""
        if self.periodic:
            raise AttributeError("a periodic orbit has Floquet multipliers, not eigenvalues: "
                                 "use .multipliers")
        m = self._model
        if m is None or ctypes.c_int.in_dll(m._c, "METHOD").value == 0:
            return self.multipliers          # maps: AUTO's values are the eigenvalues
        if self._eig is None:
            pars = {k: v for k, v in self.par.items() if k in m.pars}
            with m.using(**pars):
                self._eig = m.equilibrium(dict(self.u0)).eigenvalues
        return self._eig

    @property
    def solution(self):
        """(t, U): the solution AUTO stored for this labelled point, on AUTO's
        mesh (NTST*NCOL + 1 points; one row for an equilibrium).  t is AUTO's
        normalised time on [0, 1]: for a periodic orbit the real time is
        t * self.period (m.auto.solution(p, real_time=True) does that).  U
        has one column per variable (the Diagram's .vars), in double
        precision as AUTO wrote it.  Only labelled points are stored."""
        if self._model is None:
            raise XPPError("this point has no model")
        return self._model.auto.solution(self)

    @property
    def type(self):
        """XPP's label: EP, BP, LP, HB, PD, TR, UZ, MX, or CF for a fold of periodic
        orbits (XPPAUT 8.5; a fold of equilibria stays LP)"""
        t = bif_type(self.itp)
        if t == "LP" and self.periodic:
            return "CF"
        return t

    @property
    def fold(self):
        """True at a fold (limit point) of equilibria (LP) or of periodic orbits (CF)"""
        return self.type in ("LP", "CF")

    @property
    def stable(self):
        # AUTO marks stability by a negative point number, except on the
        # first point of a run, which it leaves unmarked
        if self.stable_override is not None:
            return self.stable_override
        return self.pt < 0

    @property
    def periodic(self):
        return self.branch < 0

    @property
    def x(self):
        return self.par[self.icp1]


class Diagram:
    """The whole AUTO diagram as a list of Points, in the order AUTO stored
    them.  Consecutive points with the same branch form one curve."""

    def __init__(self, points, var_names):
        self.points = points
        self.vars = var_names

    def __len__(self):
        return len(self.points)

    def __getitem__(self, i):
        return self.points[i]

    def __iter__(self):
        return iter(self.points)

    def __repr__(self):
        lab = [f"{p.label}:{p.type}" for p in self.points if p.label]
        return f"<Diagram {len(self.points)} points, labels {' '.join(lab)}>"

    def labeled(self):
        return [p for p in self.points if p.label]

    def special(self, kind):
        """The points of one type.  "LP" gives every fold, of equilibria and of periodic
        orbits (CF), as XPP's `auto goto LP` does; "CF" only the folds of orbits."""
        k = kind.upper()
        if k == "LP":
            return [p for p in self.points if p.type in ("LP", "CF")]
        return [p for p in self.points if p.type == k]

    def label(self, n):
        for p in self.points:
            if p.label == n:
                return p
        raise KeyError(f"no point with label {n}")

    def branches(self):
        """Split into runs of consecutive points on the same branch."""
        out, cur = [], []
        for p in self.points:
            if cur and (p.branch != cur[-1].branch or p.icp1 != cur[-1].icp1
                        or p.two_par != cur[-1].two_par or abs(p.pt) <= abs(cur[-1].pt) - 0):
                out.append(Diagram(cur, self.vars))
                cur = []
            cur.append(p)
        if cur:
            out.append(Diagram(cur, self.vars))
        return out

    def table(self, y=None):
        """numpy structured array: param, y (max), y (min), stable, type..."""
        y = y or self.vars[0]
        dt = [("branch", int), ("pt", int), ("label", int), ("type", "U2"),
              ("par", float), ("par2", float), ("ymax", float), ("ymin", float),
              ("norm", float), ("period", float), ("stable", bool), ("periodic", bool)]
        rows = [(p.branch, p.pt, p.label, p.type, p.x, p.par.get(p.icp2, np.nan),
                 p.umax[y], p.umin[y], p.norm, p.period, p.stable, p.periodic)
                for p in self.points]
        return np.array(rows, dtype=dt)

    def to_pandas(self, y=None):
        import pandas as pd
        return pd.DataFrame(self.table(y))

    def plot(self, y=None, ax=None, two_par=False, label_points=True):
        """XPP-style diagram: red = stable, black = unstable; equilibria as
        lines, periodic orbits as filled (stable) / open (unstable) circles
        at max and min of y.  two_par=True plots par2 against par."""
        import matplotlib.pyplot as plt
        ax = ax or plt.gca()
        y = y or self.vars[0]
        for br in self.branches():
            pts = br.points
            if two_par != pts[0].two_par:
                continue
            xs = np.array([p.x for p in pts])
            if two_par:
                ys = np.array([p.par[p.icp2] for p in pts])
                ax.plot(xs, ys, "-", color="C0", lw=1.5)
                continue
            st = np.array([p.stable for p in pts])
            if pts[0].periodic:
                hi = np.array([p.umax[y] for p in pts])
                lo = np.array([p.umin[y] for p in pts])
                for s, mk in ((True, "o"), (False, "o")):
                    sel = st == s
                    kw = dict(ms=3, ls="none", marker=mk,
                              color="tab:green" if s else "tab:blue",
                              mfc=None if s else "none")
                    ax.plot(xs[sel], hi[sel], **kw)
                    ax.plot(xs[sel], lo[sel], **kw)
            else:
                ys = np.array([p.u0[y] for p in pts])
                # break the line where stability changes
                start = 0
                for k in range(1, len(pts) + 1):
                    if k == len(pts) or st[k] != st[start]:
                        sl = slice(max(start - 1, 0), k)
                        ax.plot(xs[sl], ys[sl], "-", color="red" if st[start] else "black",
                                lw=2 if st[start] else 1)
                        start = k
        if label_points:
            for p in self.points:
                if p.label and p.two_par == two_par and p.type not in ("", "EP"):
                    yy = p.par[p.icp2] if two_par else (p.umax[y] if p.periodic else p.u0[y])
                    ax.annotate(p.type, (p.x, yy), fontsize=7,
                                xytext=(3, 3), textcoords="offset points")
        shown = [p for p in self.points if p.two_par == two_par]
        ax.set_xlabel(shown[0].icp1 if shown else "")
        ax.set_ylabel((shown[0].icp2 if shown else "") if two_par else y)
        return ax


class Auto:
    """AUTO for one Model (m.auto)."""

    def __init__(self, model):
        self._m = model
        self._c = model._c
        self.buttons = _buttons.build_auto(model)

    # -- state ----------------------------------------------------------
    def open(self):
        """Create the (invisible) AUTO window; done automatically."""
        self._m._press_auto([], ())

    @property
    def settings(self):
        ints, dbl = (ctypes.c_int * 13)(), (ctypes.c_double * 14)()
        self._c.pyxpp_auto_settings(ints, dbl)
        npar = self._c.pyxpp_n_auto_par()
        pars = [self._c.pyxpp_auto_par_name(i).decode() for i in range(npar)]
        return {
            "ntst": ints[0], "nmax": ints[1], "npr": ints[2], "ncol": ints[3],
            "param": pars[ints[4]] if ints[4] < npar else None,
            "param2": pars[ints[5]] if ints[5] < npar else None,
            "y": self._m.vars[ints[6]] if ints[6] < len(self._m.vars) else ints[6],
            "plot": ints[7], "ips": ints[8], "nfpar": ints[9],
            "grabbed": ints[10] == 1, "grab_label": ints[11], "open": ints[12] == 1,
            "ds": dbl[0], "dsmin": dbl[1], "dsmax": dbl[2], "parmin": dbl[3],
            "parmax": dbl[4], "normmin": dbl[5], "normmax": dbl[6], "epsl": dbl[7],
            "epsu": dbl[8], "epss": dbl[9], "xmin": dbl[10], "xmax": dbl[11],
            "ymin": dbl[12], "ymax": dbl[13], "parameters": pars,
            "par2min": ctypes.c_double.in_dll(self._c, "AutoPar2Min").value,
            "par2max": ctypes.c_double.in_dll(self._c, "AutoPar2Max").value,
        }

    # -- XPPAUT 8.5: codim-2 points and the ends of branches of periodic orbits ----
    def codim2(self):
        """XPP's table of codimension-two points (AUTO > File > codiM-2 table, XPPAUT 8.5).

        Two-parameter runs along fold (LP) and Hopf (HB) curves find Bogdanov-Takens (BT),
        cusp (CP), zero-Hopf (ZH), double Hopf (HH) and Bautin / generalised Hopf (GH)
        points.  One-parameter runs of periodic orbits whose period keeps growing add how
        the branch ends: SNIC (onto a saddle-node), HOM (a homoclinic orbit to a saddle)
        and LPO (a labelled orbit of large period to continue with Run > Fixed Period).
        Returns a list of Codim2Point; the table is cleared with the diagram."""
        node = self._c.pyxpp_node()
        npar = self._c.pyxpp_n_auto_par()
        pnames = [self._c.pyxpp_auto_par_name(i).decode() for i in range(npar)]
        vars_ = self._m.vars[:node]
        if ctypes.c_int.in_dll(self._c, "NBifs").value > 1:
            self._m._run(self._c.pyxpp_c2_scan)      # XPP finds them while drawing the 2-par view
        ints, dbl = (ctypes.c_int * 12)(), (ctypes.c_double * 11)()
        txt = ctypes.create_string_buffer(104)
        u = (ctypes.c_double * max(node, 1))()
        out = []
        for k in range(self._c.pyxpp_c2_count()):
            if self._c.pyxpp_c2_row(k, ints, dbl, txt, u, node) != 0:
                continue
            raw = txt.raw

            def cut(a, b):
                return raw[a:b].split(b"\0", 1)[0].decode(errors="replace").strip()
            oneparam = ints[5] == 1
            out.append(Codim2Point(
                type=cut(0, 8), curve=None if oneparam else ("LP" if ints[1] == 0 else "HB"),
                param=cut(8, 20), param2=None if oneparam else cut(20, 32),
                value=dbl[0], value2=None if oneparam else dbl[1],
                period=dbl[2] if oneparam else None,
                branch=ints[6] if oneparam else None, label=ints[7] if oneparam else None,
                par=CIDict({pnames[i]: dbl[3 + i] for i in range(min(npar, 8))}),
                u=CIDict(zip(vars_, list(u)[:min(ints[11], node)])),
                eigenvalues=cut(32, 104)))
        return out

    def branch_ends(self):
        """The SNIC, HOM and LPO rows of codim2(): how branches of periodic orbits end."""
        return [c for c in self.codim2() if c.type in ("SNIC", "HOM", "LPO")]

    @property
    def diagram(self):
        n = self._c.pyxpp_diag_count()
        node = self._c.pyxpp_node()
        vars_ = self._m.vars[:node]
        npar = self._c.pyxpp_n_auto_par()
        pnames = [self._c.pyxpp_auto_par_name(i).decode() for i in range(npar)]
        ints, dbl = (ctypes.c_int * 9)(), (ctypes.c_double * 23)()
        vec = (ctypes.c_double * (6 * node))()
        pts = []
        for k in range(n):
            self._c.pyxpp_diag_get(k, ints, dbl, vec)
            v = np.frombuffer(vec, dtype=float).copy()
            uhi, ulo, u0, ubar = (v[j * node:(j + 1) * node] for j in range(4))
            ev = v[4 * node:5 * node] + 1j * v[5 * node:6 * node]
            par = CIDict({pnames[i]: dbl[3 + i] for i in range(npar)})
            pts.append(Point(
                index=k, branch=ints[0], pt=ints[1], itp=ints[2], label=ints[3],
                par=par,
                icp1=pnames[ints[4]] if 0 <= ints[4] < npar else str(ints[4]),
                icp2=pnames[ints[5]] if 0 <= ints[5] < npar else str(ints[5]),
                two_par=ints[6] > 0, norm=dbl[0], period=dbl[1],
                u0=CIDict(zip(vars_, u0)), umax=CIDict(zip(vars_, uhi)),
                umin=CIDict(zip(vars_, ulo)), ubar=CIDict(zip(vars_, ubar)),
                multipliers=ev, raw_par=np.array(dbl[3:23]), raw_ubar=np.array(ubar),
                _model=self._m))
        if ctypes.c_int.in_dll(self._c, "NBifs").value <= 1:
            pts = []  # only XPP's empty placeholder node
        for i, p in enumerate(pts[:-1]):
            q = pts[i + 1]
            if abs(p.pt) == 1 and q.branch == p.branch and abs(q.pt) == 2:
                p.stable_override = q.pt < 0
        return Diagram(pts, vars_)

    def solution(self, point, real_time=False):
        """The solution AUTO stored for a labelled point (a Point or a
        label) as (t, U) on AUTO's mesh: t on [0, 1] (AUTO's normalised time;
        real_time=True multiplies it by the period of a periodic orbit), U
        with one row per mesh point and one column per variable.  See
        Point.solution."""
        if not isinstance(point, Point):
            point = self.diagram.label(int(point))
        if not point.label:
            raise XPPError("only labelled points have a stored solution "
                           "(AUTO labels every NPr-th point and the special ones; lower npr for more)")
        nrow, ndim = ctypes.c_int(), ctypes.c_int()
        dummy = (ctypes.c_double * 1)()
        c = self._c
        args = (int(point.branch), int(point.label), float(point.period))
        if c.pyxpp_auto_solution(*args, 0, ctypes.byref(nrow), ctypes.byref(ndim), dummy, dummy) != 0:
            raise XPPError(c.pyxpp_error().decode(errors="replace"))
        n, k = nrow.value, ndim.value
        t = np.empty(n)
        u = np.empty((n, k))
        rc = c.pyxpp_auto_solution(*args, n, ctypes.byref(nrow), ctypes.byref(ndim),
                                   t.ctypes.data_as(ctypes.POINTER(ctypes.c_double)),
                                   u.ctypes.data_as(ctypes.POINTER(ctypes.c_double)))
        if rc != 0:
            raise XPPError(c.pyxpp_error().decode(errors="replace"))
        node = c.pyxpp_node()
        u = u[:, :node].copy()       # two-parameter runs store extra components after the variables
        if real_time and point.periodic:
            t = t * point.period
        return t, u

    def lyapunov(self, point):
        """First Lyapunov coefficient at an HB point or a point of a
        two-parameter Hopf curve (XPP 8.1, hopf_l1.c): returns (l1, omega).
        l1 < 0: supercritical (a stable orbit is born), l1 > 0: subcritical.
        A sign change of l1 along a Hopf curve is a generalised Hopf (GH,
        Bautin) point; XPP also reports those in the log."""
        l1, om, ok = ctypes.c_double(), ctypes.c_double(), ctypes.c_int(0)
        if isinstance(point, Point) and point.raw_par is not None:
            # from the point's own parameters and state: right even after the diagram has changed
            par = (ctypes.c_double * 20)(*point.raw_par)
            n = max(len(point.raw_ubar), 1)
            u = (ctypes.c_double * n)(*point.raw_ubar)
            with self._m._call():
                rc = self._c.pyxpp_hopf_l1(par, u, ctypes.byref(l1), ctypes.byref(om), ctypes.byref(ok))
        else:
            k = point.index if isinstance(point, Point) else int(point)
            rc = self._c.pyxpp_diag_l1(k, ctypes.byref(l1), ctypes.byref(om), ctypes.byref(ok))
        if rc != 0 or not ok.value:
            raise XPPError("no Lyapunov coefficient here (not a Hopf point of an ODE?)")
        return l1.value, om.value

    def gh_points(self, curve):
        """Generalised Hopf (GH, Bautin) points on a two-parameter Hopf curve
        (a Diagram from a "two param" run at an HB point): where the first
        Lyapunov coefficient changes sign between neighbouring points, placed
        by linear interpolation of l1, as XPP 8.1 does when it draws the
        curve.  Points where omega is small next to the other eigenvalues
        (near Bogdanov-Takens or zero-Hopf) are skipped, as in XPP.
        Returns a list of dicts {par, par2, l1_before, l1_after}."""
        out, prev = [], None
        for p in curve:
            if not p.two_par:
                prev = None
                continue
            try:
                l1, om = self.lyapunov(p)
            except XPPError:
                prev = None
                continue
            others = [abs(e) for e in p.eigenvalues if abs(abs(e.imag) - om) > 1e-6 * max(om, 1)]
            if om <= 1e-3 * max(others + [1e-300]):
                prev = None
                continue
            if prev is not None and prev[1] * l1 < 0 and prev[0].branch == p.branch:
                q, l0 = prev
                f = l0 / (l0 - l1)
                out.append({"par": q.x + f * (p.x - q.x),
                            "par2": q.par[q.icp2] + f * (p.par[p.icp2] - q.par[q.icp2]),
                            "l1_before": l0, "l1_after": l1, "names": (p.icp1, p.icp2)})
            prev = (p, l1)
        return out

    # -- dialogs ----------------------------------------------------------
    def parameters(self, *names):
        """Set AUTO's parameter list (Par1..Par8).  Parameters not listed
        cannot be continued."""
        if len(names) > 8:
            raise ValueError("AUTO takes at most 8 parameters")
        for n in names:
            if n not in self._m.pars:
                raise KeyError(f"no parameter {n!r}")
        d = {f"Par{i + 1}": n for i, n in enumerate(names)}
        self._m._press_auto(["p"], (d,))

    def numerics(self, **kw):
        """Continuation numerics: ntst nmax npr ds dsmin dsmax ncol epsl epsu
        epss parmin parmax normmin normmax iad mxbf iid itmx itnw nwtn iads suppbp"""
        d = {}
        for k, v in kw.items():
            if k.lower() not in _NUMERICS:
                raise KeyError(f"unknown AUTO numeric {k!r}; have {sorted(_NUMERICS)}")
            d[_NUMERICS[k.lower()]] = v
        if d:
            self._m._press_auto(["n"], (d,))

    def axes(self, plot="hi", y=None, param=None, param2=None,
             xmin=None, xmax=None, ymin=None, ymax=None):
        """Plot type and axes.  `param`/`param2` also choose the main and
        second continuation parameters, as in XPP."""
        key = _PLOTS.get(plot, plot)
        d = {}
        if y is not None:
            d["Y-axis"] = y
        if param is not None:
            self._ensure_param(param)
            d["Main Parm"] = param
        if param2 is not None:
            self._ensure_param(param2)
            d["Secnd Parm"] = param2
        for k, v in (("Xmin", xmin), ("Xmax", xmax), ("Ymin", ymin), ("Ymax", ymax)):
            if v is not None:
                d[k] = v
        self._m._press_auto(["a", key], (d,))

    def _ensure_param(self, name):
        cur = self.settings["parameters"]
        if any(c.lower() == name.lower() for c in cur):
            return
        if self._count() > 0:
            # changing AUTO's parameter list now would give the existing points' slots new
            # meanings: a grabbed point would start the new parameter at another one's value
            raise XPPError(
                f"{name!r} is not one of AUTO's parameters {cur}; the diagram was computed without it. "
                f"Call m.auto.parameters(...) with {name!r} included (at most 8) before the first run, "
                "or m.auto.reset() first.")
        new = list(cur)
        new[-1] = name
        self.parameters(*new)

    # -- actions ------------------------------------------------------------
    def grab(self, point):
        """Select a diagram point: a label (int), a Point, or '#k' / -1 for
        the k-th / last point."""
        if isinstance(point, Point):
            ans = str(point.label) if point.label else f"#{point.index}"
        elif isinstance(point, int) and point < 0:
            ans = f"#{point}"
        else:
            ans = str(point)
        self._m._press_auto(["g"], (ans,))

    def clear_grab(self):
        self._m._press_auto(["f", "c"], ())

    def reset(self):
        """Delete the diagram and AUTO's files (File > Reset diagram).  XPP
        asks to confirm only when there is a diagram."""
        self._m._press_auto(["f", "r"], (True,) if self._count() > 0 else ())

    def run(self, param=None, *, start=None, grab=None, choice=None, y=None,
            param2=None, answers=(), initial=None, keep=False, **numerics):
        """Run AUTO and return the new points as a Diagram.

        From scratch (nothing grabbed):  start = steady | periodic |
            bdry value | homoclinic | heteroclinic.  The current initial
            conditions must be (near) an equilibrium / orbit.
        From a point: grab=<label>, then choice = what XPP offers there:
            at HB: periodic | extend | new point | two param
            at LP: (two-parameter continuation, no choice)
            at BP: switch | extend | new point | two param
            on a periodic branch: extend | fixed period
            at PD: doubling | two param | fixed period | extend
            at TR: two param | fixed period | extend
        Remaining keyword arguments go to numerics().  `answers` are extra
        replies for anything else XPP asks.

        initial: the solution a run from scratch with start="periodic",
            "bdry value", "homoclinic" or "heteroclinic" starts from, as
            (t, U) (times, and one row per time with a column per variable
            of m.vars) or a Trajectory.  Without it XPP starts from what is
            in the data browser (the last integration).  The data are put
            into the data browser (see Model.load_data), resampled at equal
            time steps if they are not equally spaced already (XPP reads the
            starting orbit at equally spaced rows).  For "periodic" the
            data are one period, U[-1] close to U[0], and the period is
            t[-1] - t[0]; for "bdry value" t runs over the problem's
            interval (XPP's boundary value problems are posed on [0, 1]).

        keep: for a run from scratch when the diagram already has points,
            keep them instead of starting a new diagram (XPP asks "Destroy
            AUTO diagram & files?"; keep=True answers no).  With XPPAUT 8.4
            the new run's labels and branch number follow the diagram's own
            and the earlier points can still be continued from.

        Two-parameter runs (choice="two param", or from a fold of equilibria)
        use epsl = epsu = Auto.two_par_tol (1e-7) unless you give them, and put
        AUTO's settings back afterwards: AUTO's default 1e-4 leaves errors of
        about 1e-4 along the curve.  If XPP opens a menu that gets no answer,
        an XPPError names it (pass `choice`).
        """
        if param is not None or y is not None or param2 is not None:
            self.axes(plot=self._plot_key(), y=y, param=param, param2=param2)
        if numerics:
            self.numerics(**numerics)
        if grab is not None:
            self.grab(grab)
        if initial is not None:
            self._load_initial(initial, start)
        # two-parameter curves: AUTO's default epsl = epsu = 1e-4 leaves errors of ~1e-4
        # along the curve; tighten them for this run only (unless given), then restore
        restore = None
        if self.two_par_tol and not {"epsl", "epsu"} & {k.lower() for k in numerics} \
                and self._is_two_parameter(choice):
            st = self.settings
            restore = {"epsl": st["epsl"], "epsu": st["epsu"]}
            self.numerics(epsl=min(self.two_par_tol, st["epsl"]), epsu=min(self.two_par_tol, st["epsu"]))
        try:
            return self._run_now(start, choice, answers, keep)
        finally:
            if restore:
                self.numerics(**restore)

    def _load_initial(self, initial, start):
        from .model import _orbit_arrays
        kind = str(start or "").strip().lower()
        if self.settings["grabbed"]:
            raise ValueError("initial= starts a run from scratch: clear the grab first "
                             "(m.auto.clear_grab()) or do not grab a point")
        if not kind or kind[0] not in "pbhe":
            raise ValueError("initial= needs start='periodic', 'bdry value', 'homoclinic' or "
                             f"'heteroclinic' (got start={start!r})")
        t, U = _orbit_arrays(self._m, initial)
        maxstor = self._m.numerics["maxstor"]
        n = len(t)
        dt = np.diff(t)
        uniform = n > 1 and np.ptp(dt) <= 1e-9 * max(abs(t[-1] - t[0]), 1e-300)
        if not uniform or n > maxstor:
            # XPP reads the starting orbit at equally spaced rows (get_start_orbit)
            n = int(min(maxstor, max(n, 2001)))
            tt = np.linspace(t[0], t[-1], n)
            U = np.column_stack([np.interp(tt, t, U[:, j]) for j in range(U.shape[1])])
            t = tt
        # XPP takes the period of a periodic start from the last stored time: start at 0
        self._m.load_data(t - t[0], U)

    #: epsl/epsu used for two-parameter runs when not given (None: AUTO's own settings)
    two_par_tol = 1e-7

    def _is_two_parameter(self, choice):
        if choice is not None:
            return "two" in str(choice).lower()
        st = self.settings
        if not st["grabbed"]:
            return False
        # at a fold of equilibria XPP continues it in two parameters without asking
        pts = [p for p in self.diagram.points if p.label == st["grab_label"]]
        return bool(pts) and pts[0].type == "LP" and not pts[0].periodic

    def _run_now(self, start, choice, answers, keep=False):
        before = self._count()
        reply = []
        if not self.settings["grabbed"]:
            if start is None:
                raise ValueError("nothing grabbed: give start='steady' (or periodic, ...)")
            # discrete maps go straight to a steady-state run (no menu)
            if ctypes.c_int.in_dll(self._c, "METHOD").value != 0:
                reply.append(start)
            if self._count() > 0:
                reply.append(not keep)  # "Destroy AUTO diagram & files?"
                if not keep:
                    before = 0          # the old points are gone; the new run starts at index 0
        else:
            self._check_restart_label()
            if choice is not None:
                reply.append(choice)
        reply.extend(answers)
        log0 = self._log_size()
        self._m._press_auto(["r"], reply)
        d = self.diagram
        new = [p for p in d.points if p.index >= before]
        if not new:
            said = self._log_since(log0)
            if "Restart label" in said and "not found" in said:
                raise XPPError("AUTO computed nothing: the grabbed label is not in AUTO's stored "
                               "solutions (" + said.strip().splitlines()[-1].strip() + ")")
            # a menu XPP opened got no answer: say so instead of returning nothing
            unanswered = [ln.split("menu", 1)[1].split("->")[0].strip()
                          for ln in self._m.transcript.splitlines()
                          if ln.startswith("menu") and "no answer on tape" in ln]
            if unanswered:
                raise XPPError(
                    f"AUTO computed nothing: XPP asked {unanswered[0]!r} and got no answer. "
                    "Pass choice=... (on a periodic branch e.g. choice='extend' or 'fixed period'; "
                    "at PD: 'doubling', 'two param', ...; see Auto.run's docstring).")
        return Diagram(new, d.vars)

    def _check_restart_label(self):
        """AUTO restarts from the grabbed label's solution in its .s file; if
        that is missing AUTO itself would crash the process: say so instead."""
        if self._m.has_delays:
            return          # delay periodic orbits are kept in memory, not in the file
        lab = self.settings["grab_label"]
        if lab <= 0:
            return
        n, k = ctypes.c_int(), ctypes.c_int()
        dummy = (ctypes.c_double * 1)()
        if self._c.pyxpp_auto_solution(0, int(lab), 0.0, 0, ctypes.byref(n), ctypes.byref(k),
                                       dummy, dummy) != 0:
            raise XPPError("cannot restart AUTO from label %d: %s"
                           % (lab, self._c.pyxpp_error().decode(errors="replace")))

    def _log_size(self):
        self._c.pyxpp_flush_log()
        try:
            return self._m._lib.logpath.stat().st_size
        except OSError:
            return 0

    def _log_since(self, pos):
        self._c.pyxpp_flush_log()
        try:
            with open(self._m._lib.logpath, "rb") as f:
                f.seek(pos)
                return f.read().decode(errors="replace")
        except OSError:
            return ""

    def _count(self):
        """number of real diagram points (XPP keeps one empty node until the
        first run)"""
        nb = ctypes.c_int.in_dll(self._c, "NBifs").value
        return self._c.pyxpp_diag_count() if nb > 1 else 0

    def _plot_key(self):
        return {0: "h", 1: "n", 2: "i", 3: "p", 4: "t", 10: "r", 11: "a"}.get(
            self.settings["plot"], "h")

    def write_pts(self, filename):
        """File > Write pts: XPP's text dump of the diagram."""
        self._m._press_auto(["f", "w"], (filename,))

    def save(self, filename):
        """File > Save diagram (reload with load())."""
        self._m._press_auto(["f", "s"], (filename,))

    def load(self, filename):
        """File > Load diagram."""
        self._m._press_auto(["f", "l"], (filename,))
