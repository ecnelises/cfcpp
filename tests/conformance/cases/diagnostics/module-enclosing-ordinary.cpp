/* cf-test
purpose = "A non-template const member retains enclosing concept dependency."
clauses = ["module.import", "temp.constr.order", "temp.constr.concept"]
years = [26]
units = ["units/semantic_enclosing_bad_ordinary.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_enclosing_bad_ordinary;
int main() {

  return X<A, B>{}.f(0); // cf-fail
}
