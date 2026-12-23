/* cf-test
purpose = "Construct a non-copyable and immovable prvalue directly in the cache."
clauses = ["range.cache.latest.iterator"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <ranges>
#include <type_traits>
struct D {
  int n;
  D(int v) : n(v) {}
  D(const D &) = delete;
  D(D &&) = delete;
};
int main() {
  int a[] = {42};
  auto v = a | std::views::transform([](int i) { return D(i); }) |
           std::views::cache_latest;
  auto i = v.begin();
  return (*i).n;
}
