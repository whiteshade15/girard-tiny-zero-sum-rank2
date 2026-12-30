#!/usr/bin/env python3
"""Is there a sequence of length >= L over C_m (+) C_n (m | n) with no tiny
zero-sum subsequence (nonempty, sum 0, cross number <= 1)?
Direct SAT encoding: y[g,j] = "multiplicity of g >= j"; r[i,h,c] = "some
sub-multiset of the first i elements (fixed order) has sum h and cost c"
(cost = cross number * n, an integer), closed under forward implications;
forbidden: r[i,0,c] for c >= 1.  Symmetry breaking (optional, per orbit):
the representative 'rep' of an Aut(G)-orbit has maximal multiplicity.
usage: tsat.py m n L [orbit_index|all|none]"""
import sys, time
from math import gcd
from pysat.solvers import Cadical153
from pysat.card import CardEnc, EncType
from pysat.formula import IDPool

m, n, L = map(int, sys.argv[1:4])
mode = sys.argv[4] if len(sys.argv) > 4 else 'all'
E = n
G = [(i, j) for i in range(m) for j in range(n)]
idx = {g: t for t, g in enumerate(G)}
N = len(G)
def add(a, b): return ((a[0]+b[0]) % m, (a[1]+b[1]) % n)
def mul(c, a): return ((c*a[0]) % m, (c*a[1]) % n)
def order(a):
    o1 = m // gcd(a[0], m); o2 = n // gcd(a[1], n)
    return o1*o2 // gcd(o1, o2)
ordr = [order(g) for g in G]
cost = [E // o for o in ordr]
addt = [[idx[add(G[a], G[b])] for b in range(N)] for a in range(N)]

# automorphism orbits
auts = []
for a in [g for g in G if mul(m, g) == (0, 0)]:
    for b in G:
        img = [idx[add(mul(i, a), mul(j, b))] for (i, j) in G]
        if len(set(img)) == N: auts.append(img)
orb = {}
for t in range(N):
    rep = min(a[t] for a in auts)
    orb.setdefault(rep, set()).add(t)
reps = sorted(orb)
reps = [r for r in reps if r != 0]

def build_and_solve(rep):
    pool = IDPool()
    s = Cadical153()
    y = {}
    for t in range(1, N):
        for c in range(1, ordr[t]):
            y[t, c] = pool.id(('y', t, c))
            if c > 1: s.add_clause([-y[t, c], y[t, c-1]])
    if rep is not None:
        for t in range(1, N):
            for c in range(1, ordr[t]):
                if c < ordr[rep]: s.add_clause([-y[t, c], y[rep, c]])
                else: s.add_clause([-y[t, c]])
    lits = list(y.values())
    for cl in CardEnc.atleast(lits=lits, bound=L, vpool=pool, encoding=EncType.seqcounter).clauses:
        s.add_clause(cl)
    els = list(range(1, N))
    # r[i][(h,c)] ; i = number of processed elements
    def R(i, h, c): return pool.id(('r', i, h, c))
    s.add_clause([R(0, 0, 0)])
    for i, g in enumerate(els):
        for h in range(N):
            for c in range(E+1):
                v = R(i, h, c)
                s.add_clause([-v, R(i+1, h, c)])
                hh, cc = h, c
                for j in range(1, ordr[g]):
                    hh = addt[hh][g]; cc += cost[g]
                    if cc > E: break
                    if hh == 0:
                        s.add_clause([-v, -y[g, j]])
                    else:
                        s.add_clause([-v, -y[g, j], R(i+1, hh, cc)])
    t0 = time.time()
    res = s.solve()
    wit = None
    if res:
        model = set(v for v in s.get_model() if v > 0)
        x = {}
        for (t, c), v in y.items():
            if v in model: x[t] = max(x.get(t, 0), c)
        wit = [(G[t], k) for t, k in sorted(x.items())]
    return res, wit, time.time()-t0

print("C_%d+C_%d L=%d |Aut|=%d orbits(nonzero)=%d" % (m, n, L, len(auts), len(reps)), flush=True)
if mode == 'none':
    print(build_and_solve(None), flush=True)
else:
    todo = reps if mode == 'all' else [reps[int(mode)]]
    anysat = False
    for r in todo:
        res, wit, dt = build_and_solve(r)
        print("orbit rep", G[r], "ord", ordr[r], "size", len(orb[r]), "->", "SAT" if res else "UNSAT", "%.1fs" % dt, wit if res else "", flush=True)
        anysat |= res
    print("RESULT", "SAT (tiny-free sequence of length >= %d exists)" % L if anysat else "UNSAT (no tiny-free sequence of length %d)" % L)
