/* cf-test
purpose = "A leading requires-clause retains the enclosing parameter when forming its normal form."
clauses = ["module.import", "temp.constr.order", "temp.constr.concept"]
years = [26]
units = ["units/semantic_enclosing_bad_leading.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_enclosing_bad_leading;
int main() {

  return X<A, B>::f(0); // cf-fail
}
