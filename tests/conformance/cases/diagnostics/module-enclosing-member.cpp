/* cf-test
purpose = "An enclosing concept parameter disqualifies a conjunction on a const member template."
clauses = ["module.import", "temp.constr.order", "temp.constr.concept"]
years = [26]
units = ["units/semantic_enclosing_bad_member.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_enclosing_bad_member;
int main() {

  return X<A, B>{}.f(0); // cf-fail
}
