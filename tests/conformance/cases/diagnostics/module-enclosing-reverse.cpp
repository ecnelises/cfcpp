/* cf-test
purpose = "Reversing the declaration order must not turn a dependent conjunction into a refinement."
clauses = ["module.import", "temp.constr.order", "temp.constr.concept"]
years = [26]
units = ["units/semantic_enclosing_bad_reverse.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_enclosing_bad_reverse;
int main() {

  return X<A, B>::f(0); // cf-fail
}
