/* cf-test
purpose = "A forward-only iterator supports advance without a decrement operation"
clauses = ["iterator.operations"]
mode = "run"
result = 42
hosted = false
*/
#include <iterator>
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
  int a[] = {0, 42, 1};
  Iter f{a}, l{a + 3};
  static_assert(std::is_same_v<decltype(std::distance(f, l)), int>);
  auto n = std::distance(f, l);
  std::advance(f, 1);
  return n == 3 ? *f : 0;
}
