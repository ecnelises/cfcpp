/* cf-test
purpose = "Shift a short range with no overlap through a forward iterator."
clauses = ["alg.shift"]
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
  int a[] = {2, 40, 3, 4, 5};
  auto r = std::shift_right(I{a}, I{a + 5}, 3);
  return r.p == a + 3 ? a[3] + a[4] : 1;
}
