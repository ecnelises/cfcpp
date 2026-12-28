/* cf-test
purpose = "A consumer concept can accept a type expansion that supplies no arguments."
clauses = ["module.import", "temp.constr.concept", "temp.variadic"]
years = [26]
units = ["units/semantic_apply_head_empty.cppm"]
mode = "run"
result = 42
*/
import semantic_apply_head_empty;
template<class... U>
concept Accept = sizeof...(U) == 0;
int main() { return eval<Accept>(); }
