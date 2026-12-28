/* cf-test
purpose = "Wrapping an enclosing parameter in a reference preserves its dependency."
clauses = ["module.import", "temp.constr.order", "temp.constr.atomic"]
units = ["units/semantic_outer_bad_reference.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_outer_bad_reference;
int main() {
  using Y = X<int>;
  return Y{}.f(0); // cf-fail
}
