/* cf-test
purpose = "Allow forward iterators without subtraction for pattern and text"
clauses = ["func.search.default"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
struct Iter {
  using difference_type = int;
  using value_type = int;
  int *p;
  int &operator*() const { return *p; }
  Iter &operator++() {
    ++p;
    return *this;
  }
  Iter operator++(int) {
    auto t = *this;
    ++*this;
    return t;
  }
  bool operator==(const Iter &) const = default;
};
int main() {
  int a[] = {1, 1, 2, 3, 4};
  int p[] = {1, 2, 3};
  std::default_searcher s(Iter{p}, Iter{p + 3});
  auto x = s(Iter{a}, Iter{a + 5});
  return x.first.p == a + 1 && x.second.p == a + 4 ? 42 : 0;
}
