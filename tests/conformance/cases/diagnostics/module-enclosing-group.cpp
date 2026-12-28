/* cf-test
purpose = "Do not normalize a list of enclosing parameters as a pack of concrete concepts."
clauses = ["module.import", "temp.constr.order", "temp.constr.concept"]
years = [26]
units = ["units/semantic_enclosing_bad_group.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_enclosing_bad_group;
int main() {

  return X<A, B>::f(0); // cf-fail
}
