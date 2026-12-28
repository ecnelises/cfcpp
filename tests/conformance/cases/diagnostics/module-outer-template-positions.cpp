/* cf-test
purpose = "Two different enclosing template template parameters preserve their own positions."
clauses = ["module.import", "temp.constr.order", "temp.constr.atomic"]
units = ["units/semantic_outer_bad_template_positions.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_outer_bad_template_positions;
int main() {
  using Y = X<R, R>;
  return Y{}.f(0); // cf-fail
}
