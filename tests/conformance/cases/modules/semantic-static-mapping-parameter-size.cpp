/* cf-test
purpose = "A fixed parameter type and the type of a global object can give equal sizes."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr"]
units = ["units/semantic_static_mapping_parameter_size.cppm"]
mode = "run"
result = 42
*/
import semantic_static_mapping_parameter_size;
int main() { return X<4>{}.f(); }
