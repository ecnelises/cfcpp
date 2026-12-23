/* cf-test
purpose = "A mutable lvalue source pair supplies mutable element references"
clauses = ["pairs.pair"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <utility>
#include <compare>
#include <concepts>
struct X {
  int n;
  X(int &x) : n(x) {}
  X(const int &) : n(-1) {}
};
int main() {
  std::pair<int, long> p(40, 2L);
  std::pair<X, int> q(p);
  return q.first.n + q.second;
}
