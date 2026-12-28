/* cf-test
purpose = "Lookup follows a second declarator back to the first in a static declaration."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr"]
units = ["units/semantic_static_constraint_list.cppm"]
mode = "run"
result = 42
*/
import semantic_static_constraint_list;
int main() {
  using A = X<4>;
  return A{}.f();
}
