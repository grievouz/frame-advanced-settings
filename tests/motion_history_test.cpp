#include "motion_history.h"
#include <cassert>

int main() {
    MotionHistory<int, 3> samples;
    assert(samples.size() == 0);
    samples.push_back(1);
    samples.push_back(2);
    assert(samples.size() == 2 && samples[0] == 1 && samples.back() == 2);
    for (int i = 3; i <= 10; ++i)
        samples.push_back(i);
    assert(samples.size() == 3);
    assert(samples[0] == 8 && samples[1] == 9 && samples[2] == 10 && samples.back() == 10);
    MotionHistory<int, 1> single;
    single.push_back(3);
    single.push_back(4);
    assert(single.size() == 1 && single.back() == 4);
}
