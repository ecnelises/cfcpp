/* cf-test
purpose = "Default construction does not require copyable elements"
clauses = ["pairs.pair"]
mode = "run"
result = 42
hosted = true
*/
#include <utility>
#include <compare>
#include <concepts>
struct X {
  int n;
  X() : n(40) {}
  X(const X &) = delete;
};
int main() {
  std::pair<X, int> p;
  return p.first.n + 2;
}
