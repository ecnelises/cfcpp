/* cf-test
purpose = "A consumer concept checks the length of a pack expanded inside an outer fold."
clauses = ["module.import", "temp.constr.concept", "temp.variadic"]
years = [26]
units = ["units/semantic_apply_head_bad_fold.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_apply_head_bad_fold;
template<class F, class... U>
concept Accept = sizeof(F) > 0 && sizeof...(U) == 2;
int main() {
  return eval<Accept, int>(); // cf-fail
}
