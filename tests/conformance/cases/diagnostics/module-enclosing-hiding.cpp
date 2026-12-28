/* cf-test
purpose = "An enclosing parameter hides a namespace concept when forming the normal form of an unqualified use."
clauses = ["module.import", "temp.constr.order", "temp.constr.concept"]
years = [26]
units = ["units/semantic_enclosing_bad_hiding.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_enclosing_bad_hiding;
int main() {

  return X<A, B>::f(0); // cf-fail
}
