/* cf-test
purpose = "A consumer-defined concept can require an expansion to be empty."
clauses = ["module.import", "temp.constr.concept", "temp.variadic"]
years = [26]
units = ["units/semantic_apply_head_bad_empty.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_apply_head_bad_empty;
template<class... U>
concept Accept = sizeof...(U) == 0;
int main() {
  return eval<Accept, int>(); // cf-fail
}
