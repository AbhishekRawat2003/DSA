#include "runner.h"

// Solution ko call karne ka helper. Signature badle to yahan change karo.
static int solve(int n, vector<vector<int>> c) {
    Solution s;
    return s.getVisibleCount(n, c);
}

// Slow but correct brute force (random test ke liye)
static int brute(int n, const vector<vector<int>>& c) {
    vector<int> owner(n, -1);
    for (int i = 0; i < (int)c.size(); i++)
        for (int s = c[i][0]; s < min(c[i][0] + c[i][1], n); s++) owner[s] = i;
    set<int> st;
    for (int o : owner) if (o >= 0) st.insert(o);
    return (int)st.size();
}

// Badi random input banane ka helper
static vector<vector<int>> makeRandom(int n, unsigned seed) {
    mt19937 rng(seed);
    vector<vector<int>> c;
    for (int i = 0; i < n; i++) {
        int l = (int)(rng() % n);
        int w = 1 + (int)(rng() % (n - l));
        c.push_back({l, w});
    }
    return c;
}

void registerTests(Runner& R) {
    // ---------- 1. Examples (problem statement se) ----------
    R.test("example 1", [] {
        expectEq(solve(10, {{0,4},{6,3},{1,5},{6,4},{7,2}}), 4);
    });
    R.test("example 2", [] {
        expectEq(solve(10, {{2,6},{0,4},{4,6}}), 2);
    });
    R.test("example 3", [] {
        expectEq(solve(5, {{0,5},{1,3}}), 2);
    });

    // ---------- 2. Edge cases ----------
    R.test("N=1 single cloth", [] { expectEq(solve(1, {{0,1}}), 1); });
    R.test("full rope cloth", [] { expectEq(solve(5, {{0,5}}), 1); });
    R.test("identical clothes", [] { expectEq(solve(5, {{0,5},{0,5}}), 1); });
    R.test("adjacent, no overlap", [] { expectEq(solve(6, {{0,3},{3,3}}), 2); });
    R.test("hidden by two together", [] { expectEq(solve(10, {{2,6},{0,4},{4,6}}), 2); });
    R.test("same spot 4 times", [] { expectEq(solve(3, {{1,1},{1,1},{1,1},{1,1}}), 1); });
    R.test("nested big->small", [] { expectEq(solve(8, {{0,8},{1,6},{2,4},{3,2}}), 4); });
    R.test("nested small->big", [] { expectEq(solve(8, {{3,2},{2,4},{1,6},{0,8}}), 1); });

    // ---------- 3. Random vs brute force ----------
    R.randomTest("random vs brute force", 3000, [](mt19937& rng) {
        int n = uniform_int_distribution<int>(1, 14)(rng);
        int m = uniform_int_distribution<int>(1, 9)(rng);
        vector<vector<int>> c;
        for (int i = 0; i < m; i++) {
            int l = uniform_int_distribution<int>(0, n - 1)(rng);
            int w = uniform_int_distribution<int>(1, n - l)(rng);
            c.push_back({l, w});
        }
        expectEq(solve(n, c), brute(n, c));
    });

    // ---------- 4. Time limit (max constraints) ----------
    auto big = makeRandom(10000, 7);
    R.timeLimit("max input under 1000 ms", 1000, [&] { solve(10000, big); });

    // ---------- 5. Time complexity (growth check) ----------
    // Solution O(N) ya O(N log N) hona chahiye. O(N*M) fail hoga.
    R.complexity("time is O(N log N) or better", {2500, 5000, 10000, 20000}, 1.2,
                 [](int n) { solve(n, makeRandom(n, n)); });

    // ---------- 6. Memory (approximate) ----------
    R.memory("extra memory under 64 MB", 64 * 1024,
             [] { solve(10000, makeRandom(10000, 9)); });
}