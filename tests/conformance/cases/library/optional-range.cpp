/* cf-test
purpose = "Value optionals become zero- or one-element views with const-correct iterator references."
clauses = ["optional.iterators","optional.syn","range.view"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <optional>
int main() {
    std::optional<int> a(40), b;
    static_assert(std::ranges::enable_view<std::optional<int>>);
    static_assert(!std::ranges::enable_borrowed_range<std::optional<int>>);
    for (auto& x : a) x += 2;
    for (int x : b) return x;
    const auto& c = a;
    static_assert(std::is_same_v<decltype(*c.begin()), const int&>);
    return c.end() - c.begin() == 1 && b.begin() == b.end() ? *a : 1;
}
