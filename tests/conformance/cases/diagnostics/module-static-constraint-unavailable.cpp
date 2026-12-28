/* cf-test
purpose = "With no other declaration of the name, the member must still be checked in its specialization."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr"]
units = ["units/semantic_static_constraint_bad_unavailable.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_static_constraint_bad_unavailable;
int main() {
  using A = X<0>;
  return A{}.f(); // cf-fail
}
