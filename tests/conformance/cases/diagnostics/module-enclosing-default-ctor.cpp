/* cf-test
purpose = "A concept-dependent condition cannot order two viable default constructors."
clauses = ["module.import", "temp.constr.order", "temp.constr.concept"]
years = [26]
units = ["units/semantic_enclosing_bad_default_ctor.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_enclosing_bad_default_ctor;
int main() {

  return X<A, B>().result; // cf-fail
}
