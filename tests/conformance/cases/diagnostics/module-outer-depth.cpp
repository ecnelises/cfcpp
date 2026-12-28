/* cf-test
purpose = "The first parameter of the class differs from the first parameter of its member template."
clauses = ["module.import", "temp.constr.order", "temp.constr.atomic"]
units = ["units/semantic_outer_bad_depth.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_outer_bad_depth;
int main() {
  using Y = X<int>;
  return Y{}.f(0); // cf-fail
}
