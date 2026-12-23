/* cf-test
purpose = "Fixed extent views model borrowed contiguous ranges and are trivially copyable."
clauses = ["span.syn","range.view","range.range"]
mode = "run"
result = 42
hosted = false
years = [23,26]
*/
#include <span>
int main() {
  using S = std::span<int, 2>;
  return (std::ranges::sized_range<S> + 2 * std::ranges::common_range<S> +
          4 * std::ranges::contiguous_range<S> +
          8 * std::ranges::borrowed_range<S> + 16 * std::ranges::view<S> +
          32 * std::is_trivially_copyable_v<S>) == 63
             ? 42
             : 0;
}
