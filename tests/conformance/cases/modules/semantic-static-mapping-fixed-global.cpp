/* cf-test
purpose = "A fixed member and a namespace constant with equal values share a converted mapping."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr"]
units = ["units/semantic_static_mapping_fixed_global.cppm"]
mode = "run"
result = 42
*/
import semantic_static_mapping_fixed_global;
int main() { return X<4>{}.f(); }
