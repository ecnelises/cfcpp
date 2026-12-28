/* cf-test
purpose = "Forwarding the class concept pack to a named fold retains the symbolic pack."
clauses = ["module.import", "temp.constr.order", "temp.constr.concept"]
years = [26]
units = ["units/semantic_enclosing_bad_forward_pack.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_enclosing_bad_forward_pack;
int main() {

  return X<A, B>::f(0); // cf-fail
}
