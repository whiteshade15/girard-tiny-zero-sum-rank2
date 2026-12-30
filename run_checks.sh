#!/bin/sh
# Reproduce the results (about 50 min on one core). Needs g++ and python3 with python-sat.
# Deterministic: no randomness anywhere.
set -e
cd "$(dirname "$0")"
g++ -O3 -march=native -o ./tsearch tsearch.cpp
python3 verify_witness.py            # lower-bound witnesses: no tiny zero-sum
python3 tsat.py 4 12 17 | tail -1    # expected: RESULT SAT
python3 tsat.py 4 12 18 | tail -1    # expected: RESULT UNSAT
for a in "4 12 18" "6 12 22" "5 15 23" "4 20 26" "5 20 28" "4 24 30"; do
  ./tsearch $a 1 | tail -1          # expected: RESULT UNSAT (six times)
done
