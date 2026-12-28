/* cf-test
purpose = "An unrelated named refinement and a forwarded dependent constraint lack a common atomic constraint."
clauses = ["module.import", "temp.constr.order", "temp.constr.concept"]
years = [26]
units = ["units/semantic_enclosing_bad_refinement.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_enclosing_bad_refinement;
int main() {

  return X<A, B>::f(0); // cf-fail
}
