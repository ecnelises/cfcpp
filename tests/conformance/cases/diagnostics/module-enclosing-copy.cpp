/* cf-test
purpose = "An enclosing concept in a conjunction cannot decide which copy constructor is eligible."
clauses = ["module.import", "temp.constr.order", "temp.constr.concept"]
years = [26]
units = ["units/semantic_enclosing_bad_copy.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_enclosing_bad_copy;
int main() {
  X<A, B> x;

  return X<A, B>(x).result; // cf-fail
}
