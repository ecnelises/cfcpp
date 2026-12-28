/* cf-test
purpose = "An enclosing concept parameter in a conjunction makes the entire trailing constraint ineligible."
clauses = ["module.import", "temp.constr.order", "temp.constr.concept"]
years = [26]
units = ["units/semantic_enclosing_bad_trailing.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_enclosing_bad_trailing;
int main() {

  return X<A, B>::f(0); // cf-fail
}
