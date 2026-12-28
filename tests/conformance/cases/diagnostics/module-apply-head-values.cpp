/* cf-test
purpose = "A failed consumer fold makes the imported constraint unsatisfied."
clauses = ["module.import", "temp.constr.concept", "temp.variadic"]
years = [26]
units = ["units/semantic_apply_head_bad_values.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_apply_head_bad_values;
template<int... N>
concept Accept = (N + ... + 0) == 6;
int main() {
  return eval<Accept, 2, 1, 2>(); // cf-fail
}
