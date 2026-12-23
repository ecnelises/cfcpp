/* cf-test
purpose = "Read elements via the iterator customization of iter_move."
clauses = ["alg.move","iterator.cust.move"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <utility>
// [iterator.cust.move] The customization must yield the same value as *i.
int moves = 0;
struct I {
  using value_type = int;
  using difference_type = std::ptrdiff_t;
  int *p;
  int &operator*() const { return *p; }
  I &operator++() {
    ++p;
    return *this;
  }
  void operator++(int) { ++p; }
  friend bool operator==(I x, int *y) { return x.p == y; }
  friend int iter_move(I i) {
    ++moves;
    return *i;
  }
};
int main() {
  int a[] = {42};
  int b[1];
  std::ranges::move(I{a}, a + 1, b);
  return moves == 1 ? b[0] : 1;
}
