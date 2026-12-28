/* cf-test
purpose = "Conversion functions are not ordered by a conjunction containing a class concept parameter."
clauses = ["module.import", "temp.constr.order", "temp.constr.concept"]
years = [26]
units = ["units/semantic_enclosing_bad_conversion.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_enclosing_bad_conversion;
int main() {

  return X<A, B>{}; // cf-fail
}
