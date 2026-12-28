/* cf-test
purpose = "Global qualification selects the namespace object despite a template parameter."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr"]
units = ["units/semantic_static_mapping_parameter_fixed.cppm"]
mode = "run"
result = 42
*/
import semantic_static_mapping_parameter_fixed;
int main() { return X<4>{}.f(); }
