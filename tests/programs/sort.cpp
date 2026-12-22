#include <algorithm>
#include <array>
#include <numeric>
constexpr int run() {
    std::array<int, 7> a{5, 4, 3, 2, 1, 6, 3};
    std::sort(a.begin(), a.end());
    if (!std::is_sorted(a.begin(), a.end())) return -1;
    auto where = std::lower_bound(a.begin(), a.end(), 3);
    return std::accumulate(a.begin(), a.end(), 0) + (where - a.begin());
}
static_assert(run() == 26);
int main() {
    return run();
}
