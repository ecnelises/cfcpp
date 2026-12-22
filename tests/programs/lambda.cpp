#include <algorithm>
#include <array>

struct Adder {
    int base;
    constexpr int apply(int x) const {
        auto f = [this](int n) { return n + base; };
        auto g = [*this](int n) { return n + this->base; };
        return f(x) + g(x);
    }
};
constexpr int run() {
    int n = 0;
    auto count = [&n](int x) { n += x; };
    count(2);
    auto old = [n]() mutable { return n++; };
    count(3);
    auto add = [base = old()](auto a, auto b) { return base + a + b; };
    int total = add(2, 3) + add(3L, 4L);
    std::array<int, 4> v{2, 4, 3, 1};
    std::sort(v.begin(), v.end(), [](const auto& x, const auto& y) { return x > y; });
    int sum = 0;
    std::for_each(v.begin(), v.end(), [&](int val) { sum += val; });
    auto twice = []<typename T>(T a) { return a + a; };
    if (v.front() != 4 || v.back() != 1 || old() != 3 || n != 5 || sum != 10) return -1;
    Adder obj{4};
    return total + twice(3) + obj.apply(6);
}
static_assert(run() == 42);
int main() {
    return run();
}
