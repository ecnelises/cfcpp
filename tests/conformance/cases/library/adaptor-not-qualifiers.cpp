/* cf-test
purpose = "Negation forwards all four combinations of const and reference category to the target"
clauses = ["func.not.fn","func.require"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
struct F {
  constexpr bool operator()() & { return false; }
  constexpr bool operator()() const & { return true; }
  constexpr bool operator()() && { return true; }
  constexpr bool operator()() const && { return false; }
};
int main() {
  auto f = std::not_fn(F{});
  const auto g = f;
  return f() && !g() && !std::move(f)() && std::move(g)() ? 42 : 0;
}
