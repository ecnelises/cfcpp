/* cf-test
purpose = "Only an engaged optional provides its contained value and a disengaged optional returns a converted fallback."
clauses = ["optional.observe","optional.ctor","optional.nullopt"]
mode = "run"
result = 42
hosted = true
*/
#include <optional>
int main() {
    std::optional<long> x = std::nullopt;
    if (x || x.has_value() || x.value_or(8) != 8) return 1;
    x.emplace(42);
    const auto& y = x;
    static_assert(std::is_same_v<decltype(*y), const long&>);
    static_assert(std::is_same_v<decltype(*std::move(x)), long&&>);
    if (!y.has_value() || y.value_or(0) != 42) return 2;
    return std::move(y).value();
}
