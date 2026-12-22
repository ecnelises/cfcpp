/* cf-test
purpose = "Default, explicit and void expected constructors participate only with eligible payloads."
clauses = ["expected.object.cons","expected.void.cons"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <expected>
struct Explicit {
  explicit Explicit(int) {}
};
using R = std::expected<Explicit, int>;
using V = std::expected<void, int>;
static_assert(!std::is_default_constructible_v<R>);
static_assert(std::is_constructible_v<R, int>);
static_assert(!std::is_convertible_v<int, R>);
static_assert(!std::is_constructible_v<V, int>);
static_assert(!std::is_constructible_v<V, std::expected<int, int>>);
static_assert(std::is_nothrow_default_constructible_v<V>);
int main() { return 42; }
