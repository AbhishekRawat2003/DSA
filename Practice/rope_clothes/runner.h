#pragma once
#include "common.h"

class Runner
{
    int passed_ = 0, failed_ = 0;

    void report(bool ok, const string &name, const string &msg = "")
    {
        const string GREEN = "\033[32m", RED = "\033[31m", RESET = "\033[0m";
        if (ok)
        {
            passed_++;
            cout << "  " << GREEN << "PASS" << RESET << "  " << name << msg << "\n";
        }
        else
        {
            failed_++;
            cout << "  " << RED << "FAIL" << RESET << "  " << name << "  " << msg << "\n";
        }
    }

    template <class F>
    void guarded(const string &name, F &&f)
    {
        try
        {
            f();
        }
        catch (const exception &e)
        {
            report(false, name, e.what());
        }
        catch (...)
        {
            report(false, name, "unknown error");
        }
    }

    static long peakMemKB()
    {
#if defined(__APPLE__)
        rusage r;
        getrusage(RUSAGE_SELF, &r);
        return r.ru_maxrss / 1024; // mac: bytes
#elif defined(__unix__)
        rusage r;
        getrusage(RUSAGE_SELF, &r);
        return r.ru_maxrss; // linux: KB
#else
        return 0;
#endif
    }

public:
    // 1) Correctness: body ke andar expectEq() use karo
    void test(const string &name, const function<void()> &body)
    {
        guarded(name, [&]
                { body(); report(true, name); });
    }

    // 2) Time limit: body is limit (ms) se zyada time le to FAIL
    void timeLimit(const string &name, double limitMs, const function<void()> &body)
    {
        guarded(name, [&]
                {
            double t0 = nowMs();
            body();
            double dt = nowMs() - t0;
            ostringstream m;
            m << " (" << fixed << setprecision(1) << dt << " ms / limit " << limitMs << " ms)";
            report(dt <= limitMs, name, m.str()); });
    }

    // 3) Time complexity: body(n) size n par chalao. Growth exponent measure karta hai.
    //    maxExp: 1.0 = O(N), 1.2 = O(N log N), 2.0 = O(N^2), 3.0 = O(N^3)
    void complexity(const string &name, const vector<int> &sizes, double maxExp,
                    const function<void(int)> &body)
    {
        guarded(name, [&]
                {
            vector<double> t;
            for (int n : sizes) {
                double best = 1e18;
                for (int rep = 0; rep < 3; rep++) {
                    double t0 = nowMs();
                    body(n);
                    best = min(best, nowMs() - t0);
                }
                t.push_back(best);
            }
            size_t k = sizes.size();
            if (t[k - 1] < 20.0) {
                report(true, name, " (too fast to measure, skipped)");
                return;
            }
            double t1 = max(t[k - 2], 1e-9), t2 = t[k - 1];
            double exp = log(t2 / t1) / log((double)sizes[k - 1] / sizes[k - 2]);
            ostringstream m;
            m << " (measured ~n^" << fixed << setprecision(2) << exp
              << ", allowed <= " << maxExp << ")";
            report(exp <= maxExp + 0.25, name, m.str()); });
    }

    // 4) Random testing: oneCase(rng) ko iterations baar chalao.
    //    Failure par iteration number dikhata hai (input dekhne ke liye oneCase mein cout karo).
    void randomTest(const string &name, int iterations, const function<void(mt19937 &)> &oneCase,
                    unsigned seed = 12345)
    {
        guarded(name, [&]
                {
            mt19937 rng(seed);
            for (int i = 0; i < iterations; i++) {
                try { oneCase(rng); }
                catch (const exception& e) {
                    report(false, name,
                           "iteration " + to_string(i) + " (seed " + to_string(seed) + "): " + e.what());
                    return;
                }
            }
            report(true, name, " (" + to_string(iterations) + " cases)"); });
    }

    // 5) Memory: body ne extra kitni KB peak memory li (approximate)
    void memory(const string &name, long limitKB, const function<void()> &body)
    {
        guarded(name, [&]
                {
            long before = peakMemKB();
            body();
            long used = peakMemKB() - before;
            report(used <= limitKB, name,
                   " (peak +" + to_string(used) + " KB / limit " + to_string(limitKB) + " KB)"); });
    }

        int finish() {
        const string color = failed_ ? "\033[31m" : "\033[32m";
        cout << "\n" << color << "RESULT: " << passed_ << " passed, " << failed_
             << " failed" << "\033[0m\n";
        return failed_ ? 1 : 0;
    }
};