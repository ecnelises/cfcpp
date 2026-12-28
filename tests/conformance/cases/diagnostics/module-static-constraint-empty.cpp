/* cf-test
purpose = "The empty class pack disables an overload despite the positive global value."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr"]
units = ["units/semantic_static_constraint_bad_empty.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_static_constraint_bad_empty;
int main() {
  using A = X<>;
  return A{}.f(); // cf-fail
}
