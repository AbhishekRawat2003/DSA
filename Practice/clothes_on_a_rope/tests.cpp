#include "runner.h"

static int solve(int L, vector<int> w)
{
    Solution s;
    return s.maxClothes(L, w);
}

// Brute force: try every subset (use only for small N)
static int brute(int L, const vector<int> &w)
{
    int n = (int)w.size(), best = 0;
    for (int mask = 0; mask < (1 << n); mask++)
    {
        long long sum = 0;
        int cnt = 0;
        for (int i = 0; i < n; i++)
            if ((mask >> i) & 1)
            {
                sum += w[i];
                cnt++;
            }
        if (sum <= L)
            best = max(best, cnt);
    }
    return best;
}

static vector<int> makeRandom(int n, unsigned seed)
{
    mt19937 rng(seed);
    vector<int> w(n);
    for (auto &x : w)
        x = 1 + (int)(rng() % 1000000000u);
    return w;
}

void registerTests(Runner &R)
{
    // ---------- 1. Examples ----------
    // ---------- 3. Boundary cases ----------

    R.test("capacity exactly equals one cloth",
           []
           { expectEq(solve(10, {10, 15, 20}), 1); });

    R.test("capacity one less than smallest cloth",
           []
           { expectEq(solve(4, {5, 6, 7}), 0); });

    R.test("all clothes fit exactly",
           []
           { expectEq(solve(15, {5, 5, 5}), 3); });

    R.test("remaining capacity cannot fit next cloth",
           []
           { expectEq(solve(10, {2, 3, 6}), 2); });

    // ---------- 4. Sorting cases ----------

    R.test("already sorted ascending",
           []
           { expectEq(solve(10, {1, 2, 3, 4, 5}), 4); });

    R.test("reverse sorted input",
           []
           { expectEq(solve(10, {5, 4, 3, 2, 1}), 4); });

    R.test("random order with duplicates",
           []
           { expectEq(solve(12, {5, 2, 4, 2, 6, 3}), 4); });

    // ---------- 5. Duplicate width cases ----------

    R.test("all equal widths with exact capacity",
           []
           { expectEq(solve(12, {3, 3, 3, 3, 3}), 4); });

    R.test("duplicates with insufficient capacity",
           []
           { expectEq(solve(10, {6, 6, 6, 6}), 1); });

    R.test("many small duplicate widths",
           []
           { expectEq(solve(20, {2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2}), 10); });

    // ---------- 6. Greedy selection cases ----------

    R.test("small clothes preferred over large clothes",
           []
           { expectEq(solve(10, {9, 8, 2, 1}), 2); });

    R.test("multiple combinations possible",
           []
           { expectEq(solve(15, {8, 7, 6, 5, 4, 3}), 3); });

    R.test("large clothes followed by small clothes",
           []
           { expectEq(solve(20, {19, 18, 2, 2, 2, 2}), 4); });

    R.test("only one combination fits maximum count",
           []
           { expectEq(solve(11, {6, 5, 4, 3, 2}), 3); });

    // ---------- 7. Large value cases ----------

    R.test("maximum capacity with maximum width",
           []
           { expectEq(solve(1000000000, {1000000000}), 1); });

    R.test("large widths with small valid clothes",
           []
           { expectEq(solve(1000000000, {1000000000, 1, 2, 3, 4}), 4); });

    R.test("sum exceeds integer capacity",
           []
           { expectEq(solve(1000000000, {500000000, 500000000, 1}), 2); });

    // ---------- 8. Large input cases ----------

    R.test("large input with all widths one",
           []
           { expectEq(solve(100000, vector<int>(200000, 1)), 100000); });

    R.test("large input with all clothes too wide",
           []
           { expectEq(solve(10, vector<int>(200000, 100)), 0); });

    // ---------- 9. Additional greedy edge cases ----------

    R.test("one large cloth and many tiny clothes",
           []
           { expectEq(solve(10, {10, 1, 1, 1, 1, 1, 1, 1, 1, 1}), 9); });

    R.test("capacity exhausted before last cloth",
           []
           { expectEq(solve(9, {1, 2, 3, 4, 5}), 3); });

    // ---------- 3. Random vs brute force ----------
    R.randomTest("random vs brute force", 3000, [](mt19937 &rng)
                 {
        int n = uniform_int_distribution<int>(0, 10)(rng);
        int L = uniform_int_distribution<int>(0, 60)(rng);
        vector<int> w(n);
        for (auto& x : w) x = uniform_int_distribution<int>(1, 20)(rng);
        expectEq(solve(L, w), brute(L, w)); });

    // ---------- 4. Time limit (max constraints: N = 1e5) ----------
    auto big = makeRandom(100000, 7);
    R.timeLimit("N=1e5 under 500 ms", 500, [&]
                { solve(1000000000, big); });

    // ---------- 5. Time complexity (greedy is O(N log N) because of sort) ----------
    R.complexity("time is O(N log N) or better", {50000, 100000, 200000, 400000}, 1.2,
                 [](int n)
                 { solve(1000000000, makeRandom(n, n)); });

    // ---------- 6. Memory ----------
    R.memory("extra memory under 64 MB", 64 * 1024,
             []
             { solve(1000000000, makeRandom(100000, 9)); });
}
