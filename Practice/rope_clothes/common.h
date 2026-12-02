#pragma once
#include <algorithm>
#include <bitset>
#include <chrono>
#include <climits>
#include <cmath>
#include <cstring>
#include <deque>
#include <functional>
#include <iomanip>
#include <iostream>
#include <map>
#include <numeric>
#include <queue>
#include <random>
#include <set>
#include <sstream>
#include <stack>
#include <stdexcept>
#include <string>
#include <tuple>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>
#if defined(__unix__) || defined(__APPLE__)
#include <sys/resource.h>
#endif
using namespace std;

// vector ko print karne ke liye: [1,2,3]
template <class T>
ostream& operator<<(ostream& os, const vector<T>& v) {
    os << "[";
    for (size_t i = 0; i < v.size(); i++) os << (i ? "," : "") << v[i];
    return os << "]";
}

struct TestFail : runtime_error {
    using runtime_error::runtime_error;
};

// Answer galat ho to test FAIL hoga aur expected/got dikhayega
template <class A, class B>
void expectEq(const A& got, const B& exp) {
    if (!(got == exp)) {
        ostringstream ss;
        ss << "expected " << exp << " but got " << got;
        throw TestFail(ss.str());
    }
}

inline double nowMs() {
    return chrono::duration<double, milli>(
               chrono::steady_clock::now().time_since_epoch())
        .count();
}