/* cf-test
purpose = "Shift an overlapping range through a forward-only iterator."
clauses = ["alg.shift"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_shift = 202202}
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
  int a[] = {2, 40, 3, 4, 5, 6, 7};
  auto r = std::ranges::shift_right(I{a}, I{a + 7}, 2);
  return r.begin().p == a + 2 && a[6] == 5 && a[4] == 3 && a[5] == 4
             ? a[2] + a[3]
             : 1;
}
