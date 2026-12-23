/* cf-test
purpose = "An unsized take sentinel exposes its underlying bound"
clauses = ["range.take.sentinel"]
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
  auto v = std::views::take(r, 2);
  auto i = v.begin();
  auto e = v.end();
  static_assert(std::ranges::forward_range<decltype(v)>);
  return i != e && e.base().p == r.a + 3 ? *++i + 2 : 0;
}
