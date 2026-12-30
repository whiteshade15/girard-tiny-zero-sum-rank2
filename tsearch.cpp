// Independent exhaustive search: is there a tiny-zero-sum-free sequence of length >= L
// over C_m + C_n (m | n)?   (cost of g = n/ord(g); tiny <=> cost <= n)
// State: R[c] = set of sums of sub-multisets of cost exactly c (rows = Z_m coord, bits = Z_n coord).
// Branching: pick element r that has MAXIMAL multiplicity v (sym=1: r ranges over Aut-orbit
// representatives, computed here by brute force; sym=0: r ranges over all nonzero elements,
// no automorphisms used at all).  Then every other element gets multiplicity <= min(v, ord-1).
// Elements processed in a fixed order; bound: len + sum_j min(v, individual max mult of j) >= L.
// usage: tsearch m n L sym
#include <bits/stdc++.h>
using namespace std;
typedef uint32_t u32;
int m, n, L, NN, maxCost;
vector<int> ea, eb, ord_, cst;
u32 FULL;
struct St { u32 R[25][8]; };  // n<=24, m<=8
static inline u32 rot(u32 x, int b) { if (!b) return x; return ((x << b) | (x >> (n - b))) & FULL; }
static inline void addOne(St &s, int g) {
    int a = ea[g], b = eb[g], w = cst[g];
    for (int c = maxCost; c >= w; --c)
        for (int r = 0; r < m; ++r) s.R[c][(r + a) % m] |= rot(s.R[c - w][r], b);
}
static inline bool zeroFree(const St &s) {
    for (int c = 1; c <= maxCost; ++c) if (s.R[c][0] & 1u) return false;
    return true;
}
// max k <= ord-1 such that adding k copies of g keeps the state tiny-free
static inline int maxMult(const St &s, int g, u32 U[][8]) {
    int a = ea[g], b = eb[g], w = cst[g], o = ord_[g];
    for (int i = 1; i < o; ++i) {
        if (i * w > maxCost) return o - 1;
        // need -(i g) in U[maxCost - i w]
        int na = ((-(i * a)) % m + m) % m, nb = ((-(i * b)) % n + n) % n;
        if (U[maxCost - i * w][na] >> nb & 1u) return i - 1;
    }
    return o - 1;
}
vector<int> orderEl; int V; long long nodes = 0; bool found = false; vector<int> mult;
void dfs(int pos, int len, const St &s) {
    ++nodes;
    if (len >= L) { found = true; return; }
    if (pos == (int)orderEl.size()) return;
    u32 U[25][8];
    for (int r = 0; r < m; ++r) U[0][r] = s.R[0][r];
    for (int c = 1; c <= maxCost; ++c) for (int r = 0; r < m; ++r) U[c][r] = U[c - 1][r] | s.R[c][r];
    int bound = len; int mm0 = 0;
    for (int p = pos; p < (int)orderEl.size(); ++p) {
        int k = min(V, maxMult(s, orderEl[p], U));
        if (p == pos) mm0 = k;
        bound += k;
    }
    if (bound < L) return;
    int g = orderEl[pos];
    St t = s;
    vector<St> sts; sts.reserve(mm0 + 1);
    sts.push_back(t);
    for (int k = 1; k <= mm0; ++k) { addOne(t, g); if (!zeroFree(t)) { mm0 = k - 1; break; } sts.push_back(t); }
    for (int k = mm0; k >= 0; --k) {
        mult[g] = k;
        dfs(pos + 1, len + k, sts[k]);
        if (found) return;
    }
    mult[g] = 0;
}
int main(int argc, char **argv) {
    m = atoi(argv[1]); n = atoi(argv[2]); L = atoi(argv[3]); int sym = atoi(argv[4]);
    if (m < 1 || m > 8 || n < 1 || n > 24 || n % m != 0) { fprintf(stderr, "need m | n, m <= 8, n <= 24\n"); return 2; }
    NN = m * n; maxCost = n; FULL = (n == 32) ? 0xffffffffu : ((1u << n) - 1);
    for (int a = 0; a < m; ++a) for (int b = 0; b < n; ++b) {
        ea.push_back(a); eb.push_back(b);
        int k = 1; while ((k * a) % m || (k * b) % n) ++k;
        ord_.push_back(k); cst.push_back(n / k);
    }
    // automorphisms by brute force: images u of (1,0) with m*u=0, v of (0,1) with n*v=0; bijective
    vector<vector<int>> auts;
    for (int u = 0; u < NN; ++u) {
        if ((m * ea[u]) % m || (m * eb[u]) % n) continue;
        for (int v = 0; v < NN; ++v) {
            if ((n * ea[v]) % m || (n * eb[v]) % n) continue;
            vector<int> img(NN); vector<char> seen(NN, 0); bool ok = true;
            for (int x = 0; x < NN && ok; ++x) {
                int A = (ea[x] * ea[u] + eb[x] * ea[v]) % m, B = (ea[x] * eb[u] + eb[x] * eb[v]) % n;
                img[x] = A * n + B; if (seen[img[x]]) ok = false; seen[img[x]] = 1;
            }
            if (ok) auts.push_back(img);
        }
    }
    vector<int> reps;
    for (int x = 1; x < NN; ++x) {
        if (sym) { int mn = x; for (auto &f : auts) mn = min(mn, f[x]); if (mn == x) reps.push_back(x); }
        else reps.push_back(x);
    }
    printf("C_%d+C_%d L=%d |Aut|=%zu sym=%d #max-element-cases=%zu\n", m, n, L, auts.size(), sym, reps.size());
    fflush(stdout);
    auto T0 = chrono::steady_clock::now();
    bool any = false;
    if (sym == 2) {  // no max-element case split, no automorphisms: plain DFS over all elements
        St s; memset(&s, 0, sizeof s); s.R[0][0] = 1u; V = 1000; mult.assign(NN, 0);
        for (int x = 1; x < NN; ++x) orderEl.push_back(x);
        dfs(0, 0, s);
        double el = chrono::duration<double>(chrono::steady_clock::now() - T0).count();
        printf("plain DFS: %s nodes=%lld t=%.1fs\n", found ? "SAT" : "UNSAT", nodes, el);
        if (found) { printf("witness:"); for (int x = 1; x < NN; ++x) if (mult[x]) printf(" (%d,%d)^%d", ea[x], eb[x], mult[x]); printf("\n"); }
        printf("RESULT %s\n", found ? "SAT" : "UNSAT"); return 0;
    }
    int skip = argc > 5 ? atoi(argv[5]) : 0;
    for (int r : reps) {
        if (skip > 0) { --skip; continue; }
        long long nd0 = nodes;
        for (int v = ord_[r] - 1; v >= 1 && !found; --v) {
            St s; memset(&s, 0, sizeof s); s.R[0][0] = 1u;
            bool ok = true;
            for (int k = 0; k < v; ++k) { addOne(s, r); if (!zeroFree(s)) { ok = false; break; } }
            if (!ok) continue;
            V = v; mult.assign(NN, 0); mult[r] = v;
            orderEl.clear();
            for (int x = 1; x < NN; ++x) if (x != r) orderEl.push_back(x);
            // heuristic order: elements of high order first (more branching early is fine either way)
            dfs(0, v, s);
        }
        double el = chrono::duration<double>(chrono::steady_clock::now() - T0).count();
        printf("max element (%d,%d) ord %d : %s  nodes=%lld  t=%.1fs\n", ea[r], eb[r], ord_[r], found ? "SAT" : "UNSAT", nodes - nd0, el);
        fflush(stdout);
        if (found) {
            any = true; printf("witness:");
            int tot = 0;
            for (int x = 1; x < NN; ++x) if (mult[x]) { printf(" (%d,%d)^%d", ea[x], eb[x], mult[x]); tot += mult[x]; }
            printf("  length %d\n", tot);
            break;
        }
    }
    printf("RESULT %s\n", any ? "SAT" : "UNSAT");
}
