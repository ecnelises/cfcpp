/* cf-test
purpose = "Comparing a function result calls the function only once."
clauses = ["expr.spaceship"]
mode = "run"
result = 42
*/
#include <compare>
int n;
int foo() { return ++n; }
int main() {
  auto x = foo() <=> 2;
  return x < 0 && n == 1 ? 42 : 1;
}
