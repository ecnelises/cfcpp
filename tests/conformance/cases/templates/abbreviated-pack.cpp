/* cf-test
purpose = "Each constrained placeholder retains its own constraint and pack status."
clauses = ["dcl.fct", "dcl.spec.auto", "temp.constr.decl", "temp.variadic"]
mode = "run"
result = 42
*/
#include <concepts>
int sum(std::integral auto x, std::integral auto... rest) {
  return (x + ... + rest);
}
int main() { return sum(12, 10, 20); }
