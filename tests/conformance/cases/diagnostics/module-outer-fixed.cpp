/* cf-test
purpose = "A member constraint on the class parameter cannot become a constraint on int at instantiation."
clauses = ["module.import", "temp.constr.order", "temp.constr.atomic"]
units = ["units/semantic_outer_bad_fixed.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_outer_bad_fixed;
int main() {
  using Y = X<int>;
  return Y{}.f(0); // cf-fail
}
