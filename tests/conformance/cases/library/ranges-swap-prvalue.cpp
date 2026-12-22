/* cf-test
purpose = "ADL exchange accepts proxy prvalues whose referred values are exchanged"
clauses = ["concept.swappable","basic.lookup.argdep"]
mode = "run"
result = 42
hosted = true
*/
#include <concepts>
struct X {
  int *p;
  friend void swap(X x, X y) noexcept { std::ranges::swap(*x.p, *y.p); }
};
int main() {
  int i = 7, j = 42;
  std::ranges::swap(X{&i}, X{&j});
  return i;
}
