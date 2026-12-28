/* cf-test
purpose = "The enclosing parameter remains symbolic in a nested class specialization."
clauses = ["module.import", "temp.constr.order", "temp.constr.atomic"]
units = ["units/semantic_outer_bad_wrapped.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_outer_bad_wrapped;
int main() {
  using Y = X<int>;
  return Y{}.f(0); // cf-fail
}
