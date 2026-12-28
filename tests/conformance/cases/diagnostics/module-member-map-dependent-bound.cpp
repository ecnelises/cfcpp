/* cf-test
purpose = "A dependent array bound in an imported class alias remains distinct from the corresponding literal."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_member_map_bad_dependent_bound.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_member_map_bad_dependent_bound;
int main() {
  using Y = X<int, 3>;
  return Y{}.f(0); // cf-fail
}
