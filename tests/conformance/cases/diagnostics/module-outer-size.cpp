/* cf-test
purpose = "An outer size query is a dependent expression even when its current value is known."
clauses = ["module.import", "temp.constr.order", "temp.constr.atomic"]
units = ["units/semantic_outer_bad_size.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_outer_bad_size;
int main() {
  using Y = X<int>;
  return Y::f(0); // cf-fail
}
