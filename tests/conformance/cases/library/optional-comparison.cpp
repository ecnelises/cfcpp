/* cf-test
purpose = "The relational operators compare values only when both operands are engaged. Empty sorts below every value."
clauses = ["optional.relops","optional.comp.with.t","optional.nullops"]
mode = "run"
result = 42
hosted = true
*/
#include <optional>
int main() {
    std::optional a{42};
    std::optional<int> empty;
    std::optional<long> b(42);
    if (a != b || !(empty < b) || !(a >= b)) return 1;
    if (a != 42 || !(41 < a) || !(empty <= 1) || !(0 > empty)) return 2;
    if (a == std::nullopt || std::nullopt != empty || !(std::nullopt < a)) return 3;
    return 42;
}
