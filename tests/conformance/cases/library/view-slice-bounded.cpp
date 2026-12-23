/* cf-test
purpose = "A forward iterator never advances past the sentinel"
clauses = ["range.drop.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
struct Iter {
  using value_type = int;
  using difference_type = std::ptrdiff_t;
  using iterator_category = std::forward_iterator_tag;
  int *p = nullptr;
  int &operator*() const { return *p; }
  Iter &operator++() {
    ++p;
    return *this;
  }
  Iter operator++(int) {
    auto i = *this;
    ++*this;
    return i;
  }
  bool operator==(const Iter &) const = default;
};
struct Limit {
  int *p = nullptr;
  friend bool operator==(Iter i, Limit e) { return i.p == e.p; }
};
struct R {
  int a[3]{7, 40, 2};
  int starts = 0;
  Iter begin() {
    ++starts;
    return Iter{a};
  }
  Limit end() { return Limit{a + 3}; }
};
int main() {
  R r;
  auto v = r | std::views::drop(9);
  return v.begin() == v.end() ? 42 : 0;
}
