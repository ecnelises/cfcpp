/* cf-test
purpose = "Reset and re-emplacement during constant evaluation restore the original optional object."
clauses = ["optional.assign","optional.mod","optional.observe"]
mode = "constexpr"
years = [23,26]
*/
#include <optional>
constexpr int run() {
    std::optional<int> a(8);
    a.reset();
    if (a) return 1;
    a.emplace(42);
    auto b = std::move(a);
    a.reset();
    return b.value_or(1);
}
static_assert(run() == 42);
