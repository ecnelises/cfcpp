/* cf-test
purpose = "A dependent conjunction cannot break a tie between converting constructors."
clauses = ["module.import", "temp.constr.order", "temp.constr.concept"]
years = [26]
units = ["units/semantic_enclosing_bad_ctor.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_enclosing_bad_ctor;
int main() {

  return X<A, B>(1).result; // cf-fail
}
