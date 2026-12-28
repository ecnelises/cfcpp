/* cf-test
purpose = "Find the static member when checking a defaulted comparison."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr"]
units = ["units/semantic_static_constraint_equality.cppm"]
mode = "run"
result = 42
*/
import semantic_static_constraint_equality;
int main() {
  using A = X<4>;
  A a;
  A b;
  a.n = 42;
  b.n = 42;
  return (a == b) ? 42 : 1;
}
