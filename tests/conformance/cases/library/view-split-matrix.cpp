/* cf-test
purpose = "Compare split and lazy_split against an independent index scan for all prefixes of a short base and pattern."
clauses = ["range.split.overview", "range.split.view", "range.split.iterator", "range.lazy.split.view", "range.lazy.split.outer", "range.lazy.split.inner"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
*/
#include <ranges>
template<class R>
bool check(R& v, int *a, int len, int *pattern, int width) {
  int start = 0;
  int fields = 0;
  for (auto field : v) {
    if (start > len || ++fields > len + 1) return false;
    int limit = start;
    while (limit < len && width != 0) {
      bool match = limit + width <= len;
      for (int j = 0; match && j < width; ++j)
        if (a[limit+j] != pattern[j]) match = false;
      if (match) break;
      ++limit;
    }
    if (!width && start < len) ++limit;
    int pos = start;
    for (auto& x : field) {
      if (pos >= limit || &x != a + pos) return false;
      ++pos;
    }
    if (pos != limit) return false;
    start = limit == len ? len + 1 : limit + width;
  }
  return len ? start == len + 1 : fields == 0;
}
int main() {
  int a[]{1, 1, 2, 1, 2, 1, 1};
  int p[]{1, 2, 1};
  for (int n = 0; n <= 7; ++n) for (int k = 0; k <= 3; ++k) {
    auto r = std::ranges::subrange(a, a+n);
    auto pattern = std::ranges::subrange(p, p+k);
    auto v = std::views::split(r, pattern);
    auto l = std::views::lazy_split(r, pattern);
    if (!check(v, a, n, p, k)) return 1;
    if (!check(l, a, n, p, k)) return 2;
  }
  return 42;
}
