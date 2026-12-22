/* cf-test
purpose = "The three-way operator preserves the contained comparison category and supports rewritten reversed comparisons."
clauses = ["optional.relops","optional.comp.with.t","optional.nullops"]
mode = "run"
result = 42
hosted = true
*/
#include <optional>
int main() {
    std::optional<double> x(42), empty;
    static_assert(std::is_same_v<decltype(x <=> empty), std::partial_ordering>);
    if ((x <=> empty) <= 0 || (x <=> 42.0) != 0 || (41.0 <=> x) >= 0) return 1;
    return (std::nullopt <=> empty) == 0 ? 42 : 2;
}
