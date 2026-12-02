#include "runner.h"

static int solve(int n) {
    Solution s;
    return s.countTilings(n);
}

// Store results here so the compiler cannot remove the work during timing
static volatile int sink = 0;
static void run(int n) { sink = solve(n); }

static const long long MOD = 1000000007LL;

// Oracle 1: Fibonacci by 2x2 matrix power. ways(n) = F(n+1).
static long long fibMod(long long n) {  // F(0)=0, F(1)=1
    struct M { long long a, b, c, d; };
    auto mul = [](M x, M y) {
        return M{(x.a * y.a + x.b * y.c) % MOD, (x.a * y.b + x.b * y.d) % MOD,
                 (x.c * y.a + x.d * y.c) % MOD, (x.c * y.b + x.d * y.d) % MOD};
    };
    M r{1, 0, 0, 1}, b{1, 1, 1, 0};
    while (n > 0) {
        if (n & 1) r = mul(r, b);
        b = mul(b, b);
        n >>= 1;
    }
    return r.b;
}

// Oracle 2: brute force, fill first empty cell (column-major), try both domino placements.
static long long brute(int n) {
    vector<int> used(2 * n, 0);  // index = col*2 + row
    function<long long()> go = [&]() -> long long {
        int i = -1;
        for (int k = 0; k < 2 * n; k++) if (!used[k]) { i = k; break; }
        if (i < 0) return 1;
        int c = i / 2, r = i % 2;
        long long total = 0;
        int j = c * 2 + (1 - r);                       // vertical partner
        if (!used[j]) {
            used[i] = used[j] = 1; total += go(); used[i] = used[j] = 0;
        }
        if (c + 1 < n) {                               // horizontal partner
            int k = (c + 1) * 2 + r;
            if (!used[k]) {
                used[i] = used[k] = 1; total += go(); used[i] = used[k] = 0;
            }
        }
        return total;
    };
    return go();
}

void registerTests(Runner& R) {
    // ---------- 1. Examples ----------
    R.test("example 1: n=2 -> 2", [] { expectEq(solve(2), 2); });
    R.test("example 2: n=3 -> 3", [] { expectEq(solve(3), 3); });
    R.test("example 3: n=4 -> 5", [] { expectEq(solve(4), 5); });

    // ---------- 2. Edge cases ----------
    R.test("n=0 (empty hallway) -> 1", [] { expectEq(solve(0), 1); });
    R.test("n=1 -> 1",                 [] { expectEq(solve(1), 1); });
    R.test("n=5 -> 8",                 [] { expectEq(solve(5), 8); });
    R.test("n=10 -> 89",               [] { expectEq(solve(10), 89); });
    R.test("n=1e6 matches matrix oracle",
           [] { expectEq(solve(1000000), (int)fibMod(1000000 + 1)); });

    // ---------- 3. Random vs brute force (small n) ----------
    R.randomTest("random n<=12 vs brute force", 500, [](mt19937& rng) {
        int n = uniform_int_distribution<int>(0, 12)(rng);
        expectEq(solve(n), (int)brute(n));
    });

    // ---------- 4. Random vs matrix oracle (large n, mod) ----------
    R.randomTest("random n<=1e6 vs matrix oracle", 300, [](mt19937& rng) {
        int n = uniform_int_distribution<int>(0, 1000000)(rng);
        expectEq(solve(n), (int)fibMod(n + 1));
    });

    // ---------- 5. Time limit ----------
    R.timeLimit("n=1e6 under 100 ms", 100, [] { run(1000000); });

    // ---------- 6. Time complexity (must be O(n)) ----------
    R.complexity("time is O(N)", {2000000, 4000000, 8000000, 16000000}, 1.2,
                 [](int n) { run(n); });

    // ---------- 7. Memory ----------
    R.memory("extra memory under 64 MB", 64 * 1024, [] { run(1000000); });
}
