#include <algorithm>
#include <numeric>
#include <vector>

constexpr int score() {
    std::vector<int> v{4, 1, 3, 2};
    v.push_back(5);
    auto w = v;
    v.clear();
    std::sort(w.begin(), w.end());
    w.erase(w.begin() + 2);
    w.insert(w.end(), 30);
    return std::accumulate(w.begin(), w.end(), 0);
}
static_assert(score() == 42);
int main() {
    return score();
}
