/* cf-test
purpose = "A consumer concept sees the actual count of class template specializations."
clauses = ["module.import", "temp.constr.concept", "temp.variadic"]
years = [26]
units = ["units/semantic_apply_head_bad_classes.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_apply_head_bad_classes;
template<class... U>
concept Accept = sizeof...(U) == 2;
int main() {
  return eval<Accept, int>(); // cf-fail
}
