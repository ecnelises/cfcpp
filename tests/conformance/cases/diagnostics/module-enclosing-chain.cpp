/* cf-test
purpose = "Keep a forwarded class concept parameter dependent through two levels of named concepts."
clauses = ["module.import", "temp.constr.order", "temp.constr.concept"]
years = [26]
units = ["units/semantic_enclosing_bad_chain.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_enclosing_bad_chain;
int main() {

  return X<A, B>::f(0); // cf-fail
}
