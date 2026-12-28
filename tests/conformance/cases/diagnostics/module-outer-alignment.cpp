/* cf-test
purpose = "An outer alignment query must not be evaluated against the instantiation during ordering."
clauses = ["module.import", "temp.constr.order", "temp.constr.atomic"]
units = ["units/semantic_outer_bad_alignment.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_outer_bad_alignment;
int main() {
  using Y = X<int>;
  return Y{}.f(0); // cf-fail
}
