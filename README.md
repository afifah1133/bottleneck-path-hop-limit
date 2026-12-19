# Toll Route with Limited Stops

A graph problem written in the style of competitive programming tasks, with a reference solution, a brute-force checker, a generator, an input validator and a test set.

Find a route from city `1` to city `N` that uses at most `L` roads and minimizes the **maximum** toll on the route. Full statement: [problem.md](problem.md).

## Repository layout

| File | Purpose |
|---|---|
| `problem.md` | Statement, constraints, examples |
| `solution.cpp` | Optimized solution, O((N + M) log M) |
| `brute.cpp` | Brute force, O(L * M) |
| `generator.cpp` | Random test generator with 7 modes |
| `validator.cpp` | Strict input validator (format and constraints) |
| `tests/` | 25 test cases (`.in` and `.out`) |
| `scripts/` | build, test generation and stress test scripts |

## Algorithm

The answer is always one of the edge weights, and the feasibility is monotone: if a route with maximum toll `X` and at most `L` roads exists, it also works for any larger limit.

1. Sort and deduplicate the edge weights.
2. Binary search on the index of the answer in that array.
3. For a candidate limit `X`, run a BFS from city `1` that only uses roads with toll `<= X`. The limit `X` is feasible if city `N` is reached within `L` BFS levels.
4. If even the largest weight is infeasible, print `-1`.

Why BFS and not Dijkstra: for a fixed limit `X` every allowed road is equivalent, so the shortest route in number of roads is exactly what matters.

**Complexity:** each check is O(N + M) and there are O(log M) checks, so O((N + M) log M) time and O(N + M) memory.

**Brute force:** `best[k][v]` is the minimum possible maximum toll to reach `v` using at most `k` roads. It is computed by relaxing every edge `L` times, which is O(L * M). It uses a different idea from the main solution, so agreement between the two is meaningful.

## Tests

`tests/` holds 25 cases:

- 01-06: hand-made (both samples, no edges, single edge, parallel edges, hop limit too small)
- 07-14: small generated cases covering every generator mode
- 15-16: medium cases (N in the thousands)
- 17-25: maximum-size cases: dense random graph, long light chain with `L = N - 1`, hop/weight tradeoff routes, disconnected graph, all-equal weights, star, and `L = 1` with many parallel edges

All inputs pass `validator.cpp`.

## Results

Environment: g++ 13, `-O2 -std=c++17`.

- **Stress test:** 5,000 random small inputs (N from 2 to 9, weights up to 1, 3, 10 or 10^9), solution compared against brute force: **5,000 / 5,000 matched, 0 mismatches**. Roughly 38% of those cases have answer `-1`, so both the reachable and unreachable branches are exercised.
- **Maximum tests (N, M up to 2 * 10^5):** each runs in about 0.07 to 0.12 seconds locally.

## How to run

```bash
./scripts/build.sh          # compile everything into bin/
./scripts/gen_tests.sh      # regenerate and validate tests/
./scripts/stress.sh 5000    # run N stress tests (default 5000)
./bin/solution < tests/01.in
```

Requires `g++` (C++17) and bash.
