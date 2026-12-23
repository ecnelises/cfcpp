/* cf-test
purpose = "Convert between mutable and const reference elements without copying."
clauses = ["tuple.cnstr"]
mode = "run"
result = 42
hosted = true
*/
#include <tuple>
#include <utility>
#include <compare>
#include <concepts>
struct X {
  int n;
};
int main() {
  X x{42};
  std::tuple<X &> p(x);
  std::tuple<const X &> q(p);
  return std::get<0>(q).n;
}
