/* cf-test
purpose = "Direct-list-initialize the iterator difference type and leave the subtraction unevaluated."
clauses = ["stmt.expand", "dcl.init.list", "dcl.type.decltype"]
mode = "run"
result = 42
years = [26]
*/
#include <cstddef>
struct Offset {
  std::ptrdiff_t n;
  constexpr explicit Offset(std::ptrdiff_t value) : n(value) {}
};
struct Iter {
  int *p;
  constexpr Iter &operator++() { ++p; return *this; }
  constexpr int &operator*() const { return *p; }
};
constexpr bool operator!=(Iter a, Iter b) { return a.p != b.p; }
Offset operator-(Iter, Iter);
constexpr Iter operator+(Iter it, Offset off) { return {it.p + off.n}; }
struct Range {
  int values[2];
  constexpr Iter begin() { return {values}; }
  constexpr Iter end() { return {values + 2}; }
};
int main() {
  Range r{{20, 22}};
  int sum = 0;
  template for (int x : r) { sum += x; }
  return sum;
}
