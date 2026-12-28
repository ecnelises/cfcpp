/* cf-test
purpose = "Forwarding two distinct enclosing concept parameters must not order the member templates."
clauses = ["module.import", "temp.constr.order", "temp.constr.concept"]
years = [26]
units = ["units/semantic_enclosing_bad_forward.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_enclosing_bad_forward;
int main() {

  return X<A, B>::f(0); // cf-fail
}
