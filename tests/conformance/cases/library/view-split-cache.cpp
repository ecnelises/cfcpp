/* cf-test
purpose = "Cache the first delimiter and recompute it after the owned range is copied."
clauses = ["range.split.overview", "range.split.view", "range.split.iterator"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
*/
#include <ranges>
struct X {
  int n;
  static inline int comparisons = 0;
  friend bool operator==(X x, X y) { ++comparisons; return x.n == y.n; }
};
struct Source : std::ranges::view_interface<Source> {
  X a[3]{{20}, {0}, {22}};
  X* begin() { return a; }
  X* end() { return a+3; }
};
int main() {
  auto v = Source{} | std::views::split(X{0});
  auto i = v.begin();
  int n = X::comparisons;
  if (!n || v.begin() != i || X::comparisons != n) return 1;
  auto copy = v;
  auto first = *copy.begin();
  if (X::comparisons <= n || first.begin() == (*i).begin()) return 2;
  first.front().n = 1;
  int x = (*i).front().n;
  return x + (*++i).front().n;
}
