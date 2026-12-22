/* cf-test
purpose = "The first alternative controls default construction even with non-default-constructible later alternatives"
clauses = ["variant.ctor","variant.monostate"]
mode = "run"
result = 42
hosted = true
*/
#include <variant>
struct X {
  X() = delete;
};
static_assert(!std::is_default_constructible_v<std::variant<X, int>>);
static_assert(std::is_default_constructible_v<std::variant<std::monostate, X>>);
int main() { return 42; }
