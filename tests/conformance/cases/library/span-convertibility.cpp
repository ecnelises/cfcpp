/* cf-test
purpose = "Conversions from a dynamic extent to a fixed extent are explicit."
clauses = ["span.cons"]
mode = "run"
result = 42
hosted = false
*/
#include <span>
int main() {
  using S = std::span<int, 2>;
  using D = std::span<int>;
  using C = std::span<const int>;
  return (std::is_convertible_v<D, S> + 2 * std::is_convertible_v<S, D> +
          4 * std::is_constructible_v<S, D> + 8 * std::is_convertible_v<S, C> +
          16 * std::is_constructible_v<S, int(&)[3]> +
          32 * std::is_default_constructible_v<S> +
          64 * std::is_convertible_v<C, D>) == 14
             ? 42
             : 0;
}
