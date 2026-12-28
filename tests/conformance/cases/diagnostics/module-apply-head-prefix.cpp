/* cf-test
purpose = "The fixed argument cannot satisfy any of the elements required by a trailing pack."
clauses = ["module.import", "temp.constr.concept", "temp.variadic"]
years = [26]
units = ["units/semantic_apply_head_bad_prefix.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_apply_head_bad_prefix;
int main() {
  return eval<Accept, int>(); // cf-fail
}
