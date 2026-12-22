/* cf-test
purpose = "Lambda template and trailing constraints participate together"
clauses = ["dcl.spec.auto","expr.prim.lambda","temp.constr.decl"]
mode = "run"
result = 42
*/
#include <concepts>
int main() {
  auto f = []<class T>
    requires std::integral<T>
  (T x)
    requires(sizeof(x) == 4)
  { return x; };
  return f(42);
}
