/* cf-test
purpose = "An enclosing constant parameter keeps a different mapping from an equal literal."
clauses = ["module.import", "temp.constr.order", "temp.constr.atomic"]
units = ["units/semantic_outer_bad_constant.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_outer_bad_constant;
int main() {
  using Y = X<4>;
  return Y{}.f(0); // cf-fail
}
