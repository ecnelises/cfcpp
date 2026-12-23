/* cf-test
purpose = "Direct construction can select an explicit element constructor"
clauses = ["pairs.pair"]
mode = "run"
result = 42
hosted = true
*/
#include <utility>
#include <compare>
#include <concepts>
struct X {
  int v;
  explicit X(int a) : v(a) {}
};
int main() {
  std::pair<X, int> p(40, 2);
  return p.first.v + p.second;
}
