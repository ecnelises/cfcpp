/* cf-test
purpose = "An identity alias does not merge positions in two template heads."
clauses = ["module.import", "temp.constr.order", "temp.constr.atomic"]
units = ["units/semantic_outer_bad_depth_alias.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_outer_bad_depth_alias;
int main() {
  using Y = X<int>;
  return Y{}.f(0); // cf-fail
}
