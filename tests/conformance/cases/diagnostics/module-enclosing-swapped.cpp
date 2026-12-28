/* cf-test
purpose = "Exchanging the supplied class arguments does not change ordering of the member declarations."
clauses = ["module.import", "temp.constr.order", "temp.constr.concept"]
years = [26]
units = ["units/semantic_enclosing_bad_swapped.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_enclosing_bad_swapped;
int main() {

  return X<B, A>::f(0); // cf-fail
}
