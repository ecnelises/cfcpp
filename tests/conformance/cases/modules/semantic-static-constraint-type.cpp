/* cf-test
purpose = "Use the current argument when a member in the condition is initialized with sizeof."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr"]
units = ["units/semantic_static_constraint_type.cppm"]
mode = "run"
result = 42
*/
import semantic_static_constraint_type;
int main() {
  using A = X<int>;
  return A{}.f();
}
