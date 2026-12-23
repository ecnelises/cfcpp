/* cf-test
purpose = "Bind a move-only callable in an rvalue closure."
clauses = ["range.transform.view"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <ranges>
#include <type_traits>
struct N {
  N() = default;
  N(N &&) = default;
  N(const N &) = delete;
  int operator()(int x) const { return x + 1; }
};
int main() {
  int a[] = {41};
  auto v = a | std::views::transform(N{});
  return v.front();
}
