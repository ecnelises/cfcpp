/* cf-test
purpose = "A specialization of an enclosing template parameter remains dependent."
clauses = ["module.import", "temp.constr.order", "temp.constr.atomic"]
units = ["units/semantic_outer_bad_template.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_outer_bad_template;
int main() {
  using Y = X<R>;
  return Y{}.f(0); // cf-fail
}
