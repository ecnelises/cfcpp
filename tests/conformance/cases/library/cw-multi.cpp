/* cf-test
purpose = "A multidimensional subscript with two constant indices produces a wrapped value"
clauses = ["const.wrap.class"]
mode = "run"
result = 42
hosted = false
years = [26]
*/
#include <utility>
struct X {
  int n;
  constexpr int operator[](int i, int j) const { return n + i + j; }
};
int main() { return std::cw<X{40}>[std::cw<1>, std::cw<1>].value; }
