/* cf-test
purpose = "A converting constructor forwards mutable lvalue tuple elements."
clauses = ["tuple.cnstr"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <tuple>
#include <utility>
#include <compare>
#include <concepts>
struct X {
  int n;
  X(int &x) : n(x) {}
  X(const int &) : n(-1) {}
};
int main() {
  std::tuple<int, int> p(40, 2);
  std::tuple<X, int> q(p);
  return std::get<0>(q).n + std::get<1>(q);
}
