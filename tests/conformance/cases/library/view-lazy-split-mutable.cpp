/* cf-test
purpose = "The const begin member requires a const forward pattern from C++26."
clauses = ["range.lazy.split.overview", "range.lazy.split.view", "range.lazy.split.outer", "range.lazy.split.outer.value", "range.lazy.split.inner"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
[cxx26]
result = 26
*/
#include <ranges>
struct Delimiter : std::ranges::view_interface<Delimiter> {
  int p[2] = {1, 2};
  int* begin() { return p; }
  int* end() { return p+2; }
};
template<class R> concept HasConstBegin = requires(const R& r) { r.begin(); };
int main() {
  int a[]{20, 1, 2, 22};
  auto v = std::views::lazy_split(a, Delimiter{});
  int n = 0;
  for (auto g : v) for (int x : g) n += x;
  if (n != 42) return 1;
  return HasConstBegin<decltype(v)> ? 42 : 26;
}
