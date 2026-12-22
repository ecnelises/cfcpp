/* cf-test
purpose = "Assignment rebinds references and the const optional wrapper still provides a mutable reference to the referent."
clauses = ["optional.ref.ctor","optional.ref.assign","optional.ref.iterators","optional.ref.observe"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <optional>
int main() {
    int x = 7, y = 40;
    std::optional<int&> a(x);
    a = y;
    const auto& c = a;
    static_assert(std::is_same_v<decltype(*c), int&>);
    static_assert(std::ranges::enable_borrowed_range<std::optional<int&>>);
    for (auto& item : c) item += 2;
    a.emplace(x);
    a.reset();
    return x == 7 && !a ? y : 1;
}
