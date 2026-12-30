# brute-force: enumerate every sub-multiset, report any nonempty zero-sum with cross number <= 1 (exact Fractions)
import sys, itertools
from fractions import Fraction
from math import gcd
def order(a,m,n):
    k=1
    while (k*a[0])%m or (k*a[1])%n: k+=1
    return k
def check(m,n,seq):
    gs=list(seq.items()); bad=0
    for ks in itertools.product(*[range(k+1) for _,k in gs]):
        if not any(ks): continue
        s0=sum(k*g[0] for (g,_),k in zip(gs,ks))%m; s1=sum(k*g[1] for (g,_),k in zip(gs,ks))%n
        cr=sum(Fraction(k,order(g,m,n)) for (g,_),k in zip(gs,ks))
        if s0==0 and s1==0 and cr<=1: bad+=1
    return sum(seq.values()), bad
# Lower-bound witnesses (0,1)^(n-1) (1,0)^(m-1) (1,1)^(m-1), length (k+2)m-3: expect bad = 0.
for m,n in [(4,12),(6,12),(5,15),(4,20),(5,20),(4,24)]:
    L,bad=check(m,n,{(0,1):n-1,(1,0):m-1,(1,1):m-1})
    print("C_%d+C_%d: length %d (= (k+2)m-3: %s), tiny zero-sums found: %d" % (m,n,L,L==(n//m+2)*m-3,bad))
print("second C_4+C_12 witness:", check(4,12,{(0,1):3,(3,10):3,(3,11):11}))
