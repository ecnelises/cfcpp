/* cf-test
purpose = "Trivial optional special members copy engagement states across resets, including an inactive union member."
clauses = ["optional.dtor","optional.assign","optional.ctor","class.copy.assign"]
mode = "run"
result = 42
hosted = true
*/
#include <optional>
using O = std::optional<int>;
static_assert(std::is_trivially_destructible_v<O>);
static_assert(std::is_trivially_copy_constructible_v<O>);
static_assert(std::is_trivially_copy_assignable_v<O>);
static_assert(std::is_trivially_copyable_v<O>);
int main() {
    O a(42), b;
    b = a;
    a.reset();
    O c = a;
    if (a || c) return 1;
    a = b;
    b = c;
    if (b) return 2;
    b = {};
    return a.value();
}
