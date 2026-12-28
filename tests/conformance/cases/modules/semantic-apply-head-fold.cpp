/* cf-test
purpose = "A consumer concept sees each selected type and the full pack at different depths."
clauses = ["module.import", "temp.constr.concept", "temp.variadic"]
years = [26]
units = ["units/semantic_apply_head_fold.cppm"]
mode = "run"
result = 42
*/
import semantic_apply_head_fold;
template<class F, class... U>
concept Accept = sizeof(F) > 0 && sizeof...(U) == 2;
int main() { return eval<Accept, int, short>(); }
