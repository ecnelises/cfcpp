/* cf-test
purpose = "The placeholder in a forwarding reference deduces an lvalue reference for an lvalue"
clauses = ["dcl.spec.auto","dcl.type.auto.deduct"]
mode = "run"
result = 42
*/
#include <concepts>
int main() {
  int n = 42;
  std::same_as<int &> auto &&r = n;
  return r;
}
