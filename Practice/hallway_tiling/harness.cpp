#include "runner.h"
#include "solution.cpp"
#include "tests.cpp"

int main() {
    Runner R;
    registerTests(R);
    return R.finish();
}
