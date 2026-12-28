/* cf-test
purpose = "A static member template has an enclosing type binding separate from the supplied type."
clauses = ["module.import", "temp.constr.order", "temp.constr.atomic"]
units = ["units/semantic_outer_bad_static.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_outer_bad_static;
int main() {
  using Y = X<int>;
  return Y::f(0); // cf-fail
}
