/* cf-test
purpose = "The supplied concepts can refine each other without ordering applications of two different parameters."
clauses = ["module.import", "temp.constr.order", "temp.constr.concept"]
years = [26]
units = ["units/semantic_enclosing_bad_different.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_enclosing_bad_different;
int main() {

  return X<A, B>::f(0); // cf-fail
}
