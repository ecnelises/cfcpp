/* cf-test
purpose = "An invalid explicit type count prevents satisfaction in the importing translation unit."
clauses = ["module.import", "temp.constr.concept", "temp.variadic"]
years = [26]
units = ["units/semantic_apply_head_bad_result.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_apply_head_bad_result;
template<class F, class... U>
concept Accept = sizeof(F) == 4 && sizeof...(U) == 2;
int main() {
  return eval<Accept, int>(); // cf-fail
}
