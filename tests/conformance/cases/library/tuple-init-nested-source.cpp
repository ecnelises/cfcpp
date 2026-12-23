/* cf-test
purpose = "A direct one-element constructor can consume the whole source tuple."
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
  X(const std::tuple<int> &t) : n(std::get<0>(t)) {}
  X(int) : n(0) {}
};
int main() {
  std::tuple<int> r(42);
  std::tuple<X> t(r);
  return std::get<0>(t).n;
}
