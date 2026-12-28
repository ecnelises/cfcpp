/* cf-test
purpose = "An unbound element type prevents folding an array size to the call-site value."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr", "temp.param"]
units = ["units/semantic_projected_bad_dependent_array.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_projected_bad_dependent_array;
int main() {
  return choose(0); // cf-fail
}
