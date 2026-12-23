/* cf-test
purpose = "Rvalue owning containers can initialize const but not mutable element views."
clauses = ["span.cons","range.range"]
mode = "run"
result = 42
hosted = true
*/
#include <span>
#include <vector>
int main() {
  using V = std::vector<int>;
  using S = std::span<int>;
  using C = std::span<const int>;
  return (std::is_constructible_v<S, V> + 2 * std::is_constructible_v<S, V &> +
          4 * std::is_constructible_v<C, V> +
          8 * std::is_constructible_v<S, const V &> +
          16 * std::is_constructible_v<C, const V &>) == 22
             ? 42
             : 0;
}
