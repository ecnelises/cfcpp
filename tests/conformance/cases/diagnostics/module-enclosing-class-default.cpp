/* cf-test
purpose = "Default arguments of the enclosing class do not order the constraints of member templates."
clauses = ["module.import", "temp.constr.order", "temp.constr.concept"]
years = [26]
units = ["units/semantic_enclosing_bad_class_default.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_enclosing_bad_class_default;
int main() {

  return X<>::f(0); // cf-fail
}
