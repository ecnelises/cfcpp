/* cf-test
purpose = "Two class parameters hide two related global concepts during ordering."
clauses = ["module.import", "temp.constr.order", "temp.constr.concept"]
years = [26]
units = ["units/semantic_enclosing_bad_hiding_pair.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_enclosing_bad_hiding_pair;
int main() {

  return X<A, B>::f(0); // cf-fail
}
