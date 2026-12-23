/* cf-test
purpose = "A two-element array is applicable to a nonthrowing binary function object"
clauses = ["tuple.apply","meta.rel"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <tuple>
#include <array>
struct F {
  int operator()(int a, int b) const noexcept { return a + b; }
};
static_assert(std::is_nothrow_applicable_v<F, std::array<int, 2>>);
int main() { return std::apply(F{}, std::array<int, 2>{40, 2}); }
