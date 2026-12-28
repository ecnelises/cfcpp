/* cf-test
purpose = "An alias for int remains distinct from the enclosing parameter instantiated with int."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_member_map_bad_fixed_alias.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_member_map_bad_fixed_alias;
int main() {
  using Y = X<int>;
  return Y{}.f(0); // cf-fail
}
