# Toll Route with Limited Stops

## Statement

A country has `N` cities numbered `1..N` and `M` bidirectional roads. The `i`-th road connects cities `u_i` and `v_i` and has a toll of `w_i`. Several roads may connect the same pair of cities, but no road connects a city to itself.

You want to travel from city `1` to city `N` using **at most `L` roads**. The cost of a route is the **largest toll** among the roads it uses (not the sum). Find the minimum possible cost, or report that no route with at most `L` roads exists.

## Input

The first line contains three integers `N`, `M`, `L`.
Each of the next `M` lines contains three integers `u_i`, `v_i`, `w_i`.

## Output

Print one integer: the minimum possible cost, or `-1` if city `N` cannot be reached from city `1` using at most `L` roads.

## Constraints

- 2 <= N <= 200 000
- 0 <= M <= 200 000
- 1 <= L <= N
- 1 <= u_i, v_i <= N, u_i != v_i
- 1 <= w_i <= 10^9

Time limit: 2 seconds. Memory limit: 256 MB.

## Examples

Input
```
5 6 3
1 2 4
2 5 4
1 3 2
3 4 2
4 5 2
1 5 9
```
Output
```
2
```

Input
```
5 6 2
1 2 4
2 5 4
1 3 2
3 4 2
4 5 2
1 5 9
```
Output
```
4
```

## Notes

In the first example the route `1 -> 3 -> 4 -> 5` uses 3 roads with maximum toll 2. With only 2 roads allowed (second example) the best route is `1 -> 2 -> 5` with maximum toll 4. The direct road `1 -> 5` costs 9.
