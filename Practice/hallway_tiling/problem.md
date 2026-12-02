# Hallway Tiling

**Difficulty:** Medium
**Topics:** Dynamic Programming, Math, Fibonacci

## Story

Aarav manages a hostel. The main hallway is a strip with 2 rows and `n` columns.
He wants to cover the whole floor with wooden dominoes. Each domino is a 1×2 piece.
It can lie flat (horizontal) or stand up (vertical).

Dominoes must not overlap, and the hallway must be covered completely with no gaps.
Two tilings are different if at least one domino is placed differently.

Aarav wants to know how many different ways he can tile the hallway.

## Problem

You are given an integer `n`, the number of columns in a 2×n hallway.

Return the number of ways to tile the hallway with 1×2 dominoes.
Since the answer can be large, return it **modulo 10^9 + 7**.

## Examples

**Example 1**

```
Input:  n = 2
Output: 2
```

**Explanation:** Both dominoes can be vertical, or both can be horizontal.

**Example 2**

```
Input:  n = 3
Output: 3
```

**Explanation:** Three tilings: all vertical, one vertical with two horizontal stacked on the other side, or two horizontal stacked with one vertical on the other side.

**Example 3**

```
Input:  n = 4
Output: 5
```

## Constraints

- `0 <= n <= 10^6`

## Function Signature

```cpp
int countTilings(int n);
```

## Hints

1. Look at the last column. Either it is covered by one vertical domino, or by two horizontal dominoes that cover the last two columns.
2. This gives a recurrence between `n`, `n-1` and `n-2`.

## Follow-up

Can you solve it in O(n) time and O(1) extra space? Can you solve it in O(log n) time?
