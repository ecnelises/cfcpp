/* cf-test
purpose = "A false member constraint rejects the call even if the global constant would satisfy it."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr"]
units = ["units/semantic_static_constraint_bad_hidden.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_static_constraint_bad_hidden;
int main() {
  using A = X<0>;
  return A{}.f(); // cf-fail
}
