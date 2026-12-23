/* cf-test
purpose = "Direct default construction admits an explicitly initialized element"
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
  explicit X() : n(42) {}
};
int main() {
  std::pair<X, int> x;
  return x.first.n + x.second;
}
