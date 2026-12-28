/* cf-test
purpose = "Send a pack of integer arguments to an importer-defined concept."
clauses = ["module.import", "temp.constr.concept", "temp.variadic"]
years = [26]
units = ["units/semantic_apply_head_values.cppm"]
mode = "run"
result = 42
*/
import semantic_apply_head_values;
template<int... N>
concept Accept = (N + ... + 0) == 6;
int main() { return eval<Accept, 2, 1, 3>(); }
