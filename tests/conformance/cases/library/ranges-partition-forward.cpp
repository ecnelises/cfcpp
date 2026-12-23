/* cf-test
purpose = "Evaluate a predicate once per element through a forward-only iterator."
clauses = ["alg.partitions"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
struct I {
  using value_type = int;
  using difference_type = std::ptrdiff_t;
  using iterator_concept = std::forward_iterator_tag;
  using iterator_category = std::forward_iterator_tag;
  int *p;
  int &operator*() const { return *p; }
  I &operator++() {
    ++p;
    return *this;
  }
  I operator++(int) {
    auto prev = *this;
    ++*this;
    return prev;
  }
  bool operator==(const I &) const = default;
};
int main() {
  int a[] = {1, 40, 2, 3, 5};
  int n = 0;
  auto s = std::ranges::partition(I{a}, I{a + 5}, [&](int x) {
    ++n;
    return !(x % 2);
  });
  return n == 5 && s.begin().p == a + 2 ? a[0] + a[1] : 1;
}
