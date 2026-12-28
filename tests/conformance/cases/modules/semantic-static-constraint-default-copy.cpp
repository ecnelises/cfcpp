/* cf-test
purpose = "Evaluate the constraint on a defaulted copy before propagating deletion."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr"]
units = ["units/semantic_static_constraint_default_copy.cppm"]
mode = "run"
result = 42
*/
import semantic_static_constraint_default_copy;
int main() {
  using A = X<4>;
  A a;
  a.n = 42;
  A b(a);
  return b.n;
}
