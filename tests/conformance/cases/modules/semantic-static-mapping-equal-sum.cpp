/* cf-test
purpose = "Fixed arithmetic compares by the converted argument value."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr"]
units = ["units/semantic_static_mapping_equal_sum.cppm"]
mode = "run"
result = 42
*/
import semantic_static_mapping_equal_sum;
int main() { return X<4>{}.f(); }
