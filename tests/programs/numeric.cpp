#include <array>
#include <numeric>
#include <utility>
constexpr int f() {
    std::array<int, 5> v{5, 4, 3, 2, 1};
    auto p = std::make_pair(2, 6);
    std::swap(v[0], v[2]);
    return std::accumulate(v.begin(), v.end(), 0) + std::gcd(48, 18) + p.first + std::lcm(2, 3);
}
static_assert(f() == 29);
int main() {
    return f();
}
