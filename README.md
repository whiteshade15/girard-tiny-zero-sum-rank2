# Girard's rank-two tiny zero-sum conjecture: six small open cases verified by computer

Cyrus White (whiteshade15), 30 December 2026.

Both search programs and this text were written by AI instances (Claude, Anthropic). Two further, separate AI instances reviewed them. Read the reservations below.

## The question
Let G be a finite abelian group. For a sequence (multiset) S = g_1⋯g_l over G, the **cross number** is k(S) = Σ 1/ord(g_i). A subsequence T is a **tiny zero-sum** if it is nonempty, sums to 0 and has k(T) ≤ 1. Then **t(G)** is the least t such that every sequence of length t over G has a tiny zero-sum subsequence, and η(G) is the least length that forces a nonempty zero-sum subsequence of length at most exp(G). A tiny zero-sum T has length at most exp(G)·k(T) ≤ exp(G), so η(G) ≤ t(G).

Girard (B. Girard, *On a combinatorial problem of Erdős, Kleitman and Lemke*, Adv. Math. 231 (2012) 1843–1857, Conjecture 1, as cited by Mu–Qi–Yang) conjectured, for all m, k ≥ 1:

  **P(m,k):** t(C_m ⊕ C_km) = η(C_m ⊕ C_km) = (k+2)m − 2.

The value η(C_m ⊕ C_km) = (k+2)m − 2 is known (Schmid 2012, Thm 4.1, as cited by Mu–Qi–Yang), so P(m,k) amounts to the upper bound t ≤ (k+2)m − 2.

**State of the art.** Mu, Qi and Yang (*Tiny zero-sum subsequences over finite abelian groups of rank two*, [arXiv:2612.46627v1](https://arxiv.org/abs/2612.46627), preprint, 29 Dec 2026, not refereed) prove the following:
- t(C_n²) = 3n − 2 (Theorem 1.1, the case k = 1);
- P(m,k) for k ≥ 7, for m ≤ 3, for p-groups, and for k = 2 with m a prime power (Theorem 1.2).

They also list earlier results: P(p^a, 1) (Girard), P(2,p), P(3,p) for p ≥ 5, P(m,1) when Σ_{p|m} 1/p < 1, and P(2,p^a). None of these covers the six groups below: there m ∈ {4,5,6}, no group is a p-group, and the only case with k = 2 has m = 6.

## Result

| group | (m,k) | t(G) | SAT program (`tsat.py`) | C++ search (`tsearch.cpp`) |
|---|---|---|---|---|
| C_4 ⊕ C_12 | (4,3) | 18 | `logs/sat/sat_4_12_18.log`, and the same without symmetry reduction | `logs/cpp/cpp_4_12_18*.log` (orbit, all-element and no-symmetry modes) |
| C_6 ⊕ C_12 | (6,2) | 22 | `logs/sat/sat_6_12_22.log` | `logs/cpp/cpp_6_12_22.log` |
| C_5 ⊕ C_15 | (5,3) | 23 | `logs/sat/sat_5_15_23.log` | `logs/cpp/cpp_5_15_23.log`, and `cpp_5_15_23_all_elements.log` (no automorphisms; 74 cases) |
| C_4 ⊕ C_20 | (4,5) | 26 | `logs/sat/sat_4_20_26.log` | `logs/cpp/cpp_4_20_26.log` |
| C_5 ⊕ C_20 | (5,4) | 28 | not run to the end | `logs/cpp/cpp_5_20_28.log` |
| C_4 ⊕ C_24 | (4,6) | 30 | not run to the end | `logs/cpp/cpp_4_24_30.log` |

In each of these groups, **no sequence of length (k+2)m − 2 is free of tiny zero-sums**, so P(m,k) holds. The matching lower bound is also checked directly: the sequence (0,1)^{n−1} (1,0)^{m−1} (1,1)^{m−1} of length (k+2)m − 3 has no tiny zero-sum subsequence (brute force over all sub-multisets with exact fractions: `verify_witness.py`).

### Reservations
- These are computer proofs. There is no human-readable proof and no independently checkable certificate (no DRAT proof).
- The first four groups were each decided by two programs written separately: a SAT encoding solved with CaDiCaL, and an exhaustive C++ search. The last two groups, C_5 ⊕ C_20 and C_4 ⊕ C_24, were decided by the C++ search only, and only with the orbit-splitting symmetry reduction. That is the weakest point.
- Both programs rely on the same elementary reduction: a tiny zero-sum exists if and only if some sub-multiset reaches sum 0 with cost c ∈ [1, n], where the cost of g is n/ord(g).
- Both programs use the same symmetry reduction, which is sound: an automorphism of G sends the element of maximal multiplicity to a fixed representative of its Aut(G)-orbit, and one run is made per orbit. Runs without this reduction exist for C_4 ⊕ C_12 (both programs) and for C_5 ⊕ C_15 (C++), and they agree.
- **Validation.** Both programs reproduce known values in both directions (SAT at length t − 1, UNSAT at t): t(C_2⊕C_6)=8, t(C_3⊕C_3)=7, t(C_3⊕C_6)=10, t(C_4⊕C_4)=10, t(C_2⊕C_8)=10 and t(C_3⊕C_12)=16 (`logs/sanity/`). The C++ search also reproduces t(C_n) = n for n ≤ 24 (Lemke–Kleitman).
- **Prior art.** We searched GitHub, arXiv and OpenAlex on 30 Dec 2026 and found no earlier computation of these cases. That does not prove that none exists.

## Method
- A tiny-zero-sum-free sequence uses g at most ord(g) − 1 times and never uses 0.
- **`tsat.py`** has variables y[g,j] ("g occurs at least j times") and r[i,h,c] ("a sub-multiset of the first i elements has sum h and cost c"). The constraints are:
  - forward implications for every multiplicity;
  - r[·,0,c] is forbidden for every c ≥ 1;
  - a sequential-counter constraint gives length ≥ L;
  - for symmetry, every multiplicity is at most that of the orbit representative.
- **`tsearch.cpp`** is a depth-first search over multiplicities. Bitsets hold, for each exact cost, the set of reachable sums. Pruning uses the exact maximal extra multiplicity of each remaining element. Mode 1 runs one case per Aut-orbit, mode 0 one case per nonzero element (no automorphisms), and mode 2 a plain search.

## Reproduce
`sh run_checks.sh` takes about 50 minutes on one core. It needs g++ (the code uses `bits/stdc++.h`) and python3 with python-sat. Our runs used g++ 13.3.0 and python-sat 1.9.dev28.

Expected output: `RESULT SAT` for C_4 ⊕ C_12 at length 17, then `RESULT UNSAT` for each of the six groups. The C++ search is deterministic: the node counts in the logs are a fingerprint of the run.

## Licence
MIT.
