/* cf-test
purpose = "Use multipass iteration without indexing or subtraction."
clauses = ["equal.range"]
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
  int a[] = {2, 40, 40, 43};
  auto r = std::ranges::equal_range(I{a}, I{a + 4}, 40);
  return r.begin().p == a + 1 && r.end().p == a + 3 ? 42 : 1;
}
