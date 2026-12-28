/* cf-test
purpose = "A deduced constant parameter is not a literal during ordering."
clauses = ["module.import", "temp.constr.order", "temp.constr.atomic"]
units = ["units/semantic_outer_bad_auto.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_outer_bad_auto;
int main() {
  using Y = X<4>;
  return Y{}.f(0); // cf-fail
}
