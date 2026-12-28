/* cf-test
purpose = "Check a compound requirement through a consumer concept with an additional type pack."
clauses = ["module.import", "temp.constr.concept", "temp.variadic"]
years = [26]
units = ["units/semantic_apply_head_result.cppm"]
mode = "run"
result = 42
*/
import semantic_apply_head_result;
template<class F, class... U>
concept Accept = sizeof(F) == 4 && sizeof...(U) == 2;
int main() { return eval<Accept, int, short>(); }
