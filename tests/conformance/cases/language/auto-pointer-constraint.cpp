/* cf-test
purpose = "Apply the constraint to the placeholder underneath pointer qualifiers."
clauses = ["dcl.type.auto.deduct", "temp.constr.constr"]
mode = "run"
result = 42
*/
#include <concepts>
int main() {
  const int n = 42;
  const int *const p = &n;
  const std::same_as<int> auto *const *q = &p;
  static_assert(std::same_as<decltype(q), const int *const *>);
  return **q;
}
