#include "smart_ptr.hpp"

#include <cassert>
#include <iostream>
#include <thread>
#include <vector>

namespace {

struct Widget {
    explicit Widget(int v) : value(v) {}
    int value;
    int double_value() const { return value * 2; }
};

struct Tracker {
    Tracker() { ++alive; }
    ~Tracker() { --alive; }

    static int alive;
};

int Tracker::alive = 0;

} // namespace

int main() {
    {
        // Default construction: null pointer, but counter starts at 1.
        smart_ptr<int> sp;
        assert(sp.get() == nullptr);
        assert(sp.use_count() == 0);
    }

    {
        // Copying shares ownership; deref edits should be visible through both.
        smart_ptr<int> sp1(new int(1));
        assert(sp1.get() != nullptr);
        assert(sp1.use_count() == 1);
        assert(*sp1 == 1);

        smart_ptr<int> sp2 = sp1;
        assert(sp1.use_count() == 2);
        assert(sp2.use_count() == 2);
        *sp2 = 5;
        assert(*sp1 == 5);
    }

    {
        // Reference count drops when a copy goes out of scope.
        smart_ptr<int> sp1(new int(10));
        assert(sp1.use_count() == 1);
        {
            smart_ptr<int> sp2 = sp1;
            assert(sp1.use_count() == 2);
            assert(sp2.use_count() == 2);
        }
        assert(sp1.use_count() == 1);
    }

    {
        // operator-> should forward member access correctly.
        smart_ptr<Widget> sp(new Widget(7));
        assert(sp->value == 7);
        assert(sp->double_value() == 14);
    }

    {
        // Const access should still allow deref and member access.
        smart_ptr<Widget> sp(new Widget(3));
        const smart_ptr<Widget> csp = sp;
        assert((*csp).value == 3);
        assert(csp->double_value() == 6);
        assert(sp.use_count() == 2);
        assert(csp.use_count() == 2);
    }

    {
        // Copy assignment should share ownership and update counts.
        smart_ptr<int> sp1(new int(42));
        smart_ptr<int> sp2;
        assert(sp1.use_count() == 1);
        assert(sp2.use_count() == 0);
        sp2 = sp1;
        assert(sp1.use_count() == 2);
        assert(sp2.use_count() == 2);
        assert(*sp2 == 42);
    }

    {
        // Lifetime check: object should be deleted only after last owner dies.
        assert(Tracker::alive == 0);
        smart_ptr<Tracker> sp1(new Tracker());
        assert(Tracker::alive == 1);
        {
            smart_ptr<Tracker> sp2 = sp1;
            assert(Tracker::alive == 1);
            assert(sp1.use_count() == 2);
        }
        assert(Tracker::alive == 1);
        assert(sp1.use_count() == 1);
    }
    assert(Tracker::alive == 0);

    {
        // Multithreaded copy/destruction should keep ref-count consistent.
        smart_ptr<int> sp(new int(123));
        const int kThreads = 8;
        const int kIters = 50000;
        std::vector<std::thread> threads;
        threads.reserve(kThreads);
        for (int i = 0; i < kThreads; ++i) {
            threads.push_back(std::thread([&sp]() {
                for (int j = 0; j < kIters; ++j) {
                    smart_ptr<int> local = sp;
                    assert(*local == 123);
                }
            }));
        }
        for (int i = 0; i < kThreads; ++i) {
            threads[i].join();
        }
        assert(sp.use_count() == 1);
    }

    std::cout << "All tests passed." << std::endl;
    return 0;
}
