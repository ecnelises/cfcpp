/* cf-test
purpose = "Forwarding the enclosing parameter in the first concept argument must preserve dependency."
clauses = ["module.import", "temp.constr.order", "temp.constr.concept"]
years = [26]
units = ["units/semantic_enclosing_bad_first.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_enclosing_bad_first;
int main() {

  return X<A, B>::f(0); // cf-fail
}
