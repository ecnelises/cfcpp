/* cf-test
purpose = "Two enclosing value parameters are distinct despite equal arguments."
clauses = ["module.import", "temp.constr.order", "temp.constr.atomic"]
units = ["units/semantic_outer_bad_constant_positions.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_outer_bad_constant_positions;
int main() {
  using Y = X<4, 4>;
  return Y{}.f(0); // cf-fail
}
