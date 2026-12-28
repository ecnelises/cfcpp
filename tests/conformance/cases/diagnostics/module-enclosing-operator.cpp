/* cf-test
purpose = "An ordinary call operator with a concept-dependent conjunction stays unordered."
clauses = ["module.import", "temp.constr.order", "temp.constr.concept"]
years = [26]
units = ["units/semantic_enclosing_bad_operator.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_enclosing_bad_operator;
int main() {

  return X<A, B>{}(0); // cf-fail
}
