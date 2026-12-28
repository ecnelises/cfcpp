/* cf-test
purpose = "Adding a conjunct to a forwarded dependent concept does not make the overload more constrained."
clauses = ["module.import", "temp.constr.order", "temp.constr.concept"]
years = [26]
units = ["units/semantic_enclosing_bad_same.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_enclosing_bad_same;
int main() {

  return X<A, B>::f(0); // cf-fail
}
