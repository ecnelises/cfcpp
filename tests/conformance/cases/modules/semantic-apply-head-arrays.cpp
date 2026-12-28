/* cf-test
purpose = "A consumer-defined concept receives the expanded fixed-bound arrays."
clauses = ["module.import", "temp.constr.concept", "temp.variadic"]
years = [26]
units = ["units/semantic_apply_head_arrays.cppm"]
mode = "run"
result = 42
*/
import semantic_apply_head_arrays;
template<class... U>
concept Accept = (sizeof(U) + ... + 0) == 12;
int main() { return eval<Accept, int, short>(); }
