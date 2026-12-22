/* cf-test
purpose = "A constrained placeholder in a local declaration can deduce an integer"
clauses = ["dcl.spec.auto","dcl.type.auto.deduct"]
mode = "run"
result = 42
*/
#include <concepts>
int main() {
  std::integral auto n = 42;
  return n;
}
