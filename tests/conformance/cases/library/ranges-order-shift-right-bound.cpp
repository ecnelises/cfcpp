/* cf-test
purpose = "Do not exceed the operation bound when shifting a forward-only range."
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
int swaps = 0;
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
  friend void iter_swap(I a, I b) {
    ++swaps;
    int t = *a;
    *a = *b;
    *b = t;
  }
  bool operator==(const I &) const = default;
};
int main() {
  int a[] = {2, 40, 3, 4, 5, 6, 7};
  std::ranges::shift_right(I{a}, I{a + 7}, 2);
  return swaps <= 5 && a[6] == 5 ? a[2] + a[3] : 1;
}
