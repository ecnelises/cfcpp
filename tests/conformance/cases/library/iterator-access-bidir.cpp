/* cf-test
purpose = "Negative advance decrements a bidirectional iterator"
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
  Iter &operator--() {
    --p;
    return *this;
  }
  Iter operator--(int) {
    auto t = *this;
    --*this;
    return t;
  }
  bool operator==(const Iter &) const = default;
};
int main() {
  int a[]{0, 42};
  Iter i{a + 2};
  std::advance(i, -1);
  return *i;
}
