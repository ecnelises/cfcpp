/* cf-test
purpose = "A non-template static member must retain its enclosing constraint scope."
clauses = ["module.import", "temp.constr.order", "temp.constr.concept"]
years = [26]
units = ["units/semantic_enclosing_bad_static.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_enclosing_bad_static;
int main() {

  return X<A, B>::f(0); // cf-fail
}
