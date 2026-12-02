#include "common.h"

// PROBLEM: Hallway Tiling (Dynamic Programming)
// Full story, examples and constraints: see problem.md
//
// n : number of columns in a 2 x n hallway
// Return the number of ways to tile it with 1x2 dominoes, modulo 1e9+7.
typedef long long ll;
class Solution
{
    const ll MOD = 1e9 + 7;

public:
    int countTilings(int n)
    {
        // vector<vector<int>> dp(2,vector<int>(n,-1));

        if (n <= 1)
            return 1;
        ll prev = 1, cur = 1;
        for (int i = 2; i <= n; i++)
        {
            ll next = (cur + prev) % MOD;
            prev = cur;
            cur = next;
        }
        return (int)cur;
    }
};
