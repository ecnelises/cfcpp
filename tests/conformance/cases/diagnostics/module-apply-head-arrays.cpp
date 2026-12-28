/* cf-test
purpose = "The consumer checks the total extent of the expanded array arguments."
clauses = ["module.import", "temp.constr.concept", "temp.variadic"]
years = [26]
units = ["units/semantic_apply_head_bad_arrays.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_apply_head_bad_arrays;
template<class... U>
concept Accept = (sizeof(U) + ... + 0) == 12;
int main() {
  return eval<Accept, int>(); // cf-fail
}
