# Clothes on a Rope

**Difficulty:** Medium
**Topics:** Greedy, Sorting
**Tags:** Greedy, Sorting, Optimization

## Story

Riya runs a small hostel with a single long clothesline. Every Sunday, all the guests
rush to hang their laundry at the same time.

The clothesline is `ropeLength` meters long. Each meter is one unit of space.
Each guest's cloth needs a continuous stretch of rope, and the cloth needs `widths[i]`
meters of it. Two clothes cannot share the same meter of rope, because they would
hang on top of each other and dry badly.

Riya wants as many clothes as possible on the line before the rain starts.
She does not care which guest's cloth goes up. She only cares about the count.

Your task is to help her find the maximum number of clothes that can be hung.

## Problem

You are given:

- an integer `ropeLength`, the total length of the clothesline in meters
- an integer array `widths`, where `widths[i]` is the rope length needed for cloth `i`

Return the **maximum number of clothes** that can be hung on the rope.
Clothes must not overlap, and each cloth must fit completely inside the rope.

## Examples

**Example 1**

```
Input:  ropeLength = 10, widths = [4,3,5,2]
Output: 3
```

**Explanation:** Choose the cloths with widths 2, 3 and 4. Their total is 9, which is at most 10.
Adding the cloth of width 5 would make the total 14, which is more than 10. So the answer is 3.

**Example 2**

```
Input:  ropeLength = 5, widths = [3,3,3]
Output: 1
```

**Explanation:** Two cloths need 6 meters, but the rope has only 5. So only one cloth fits.

**Example 3**

```
Input:  ropeLength = 6, widths = [1,2,3,4]
Output: 3
```

**Explanation:** Choose the cloths with widths 1, 2 and 3. Their total is exactly 6.

## Constraints

- `0 <= ropeLength <= 10^9`
- `0 <= widths.length <= 10^5`
- `1 <= widths[i] <= 10^9`

## Function Signature

```cpp
int maxClothes(int ropeLength, vector<int>& widths);
```

## Hints

1. If you want to fit as many clothes as possible, which clothes should you pick first?
2. Think about what happens if you always choose the cloth that uses the least rope.

## Follow-up

Can you solve it in O(N log N) time? Can you explain why picking the smallest cloth each time gives the best answer?
