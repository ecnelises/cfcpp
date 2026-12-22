/* cf-test
purpose = "Explicit const and reference declarators do not become part of the placeholder argument"
clauses = ["dcl.spec.auto","dcl.type.auto.deduct"]
mode = "run"
result = 42
*/
#include <concepts>
int main() {
  const std::same_as<int> auto n = 42;
  const std::same_as<int> auto &z = n;
  return z;
}
