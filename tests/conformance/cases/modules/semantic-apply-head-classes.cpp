/* cf-test
purpose = "The importer receives class types formed using an exported class template."
clauses = ["module.import", "temp.constr.concept", "temp.variadic"]
years = [26]
units = ["units/semantic_apply_head_classes.cppm"]
mode = "run"
result = 42
*/
import semantic_apply_head_classes;
template<class... U>
concept Accept = sizeof...(U) == 2;
int main() { return eval<Accept, int, short>(); }
