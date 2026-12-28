/* cf-test
purpose = "A concept parameter supplied by a dependent default remains ineligible for subsumption."
clauses = ["module.import", "temp.constr.order", "temp.constr.concept"]
years = [26]
units = ["units/semantic_enclosing_bad_default.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_enclosing_bad_default;
int main() {

  return X<A, B>::f(0); // cf-fail
}
