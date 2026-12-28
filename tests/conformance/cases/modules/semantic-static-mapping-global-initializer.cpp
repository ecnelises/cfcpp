/* cf-test
purpose = "An earlier member cannot make a globally qualified initializer dependent."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr"]
units = ["units/semantic_static_mapping_global_initializer.cppm"]
mode = "run"
result = 42
*/
import semantic_static_mapping_global_initializer;
int main() { return X<4>{}.f(); }
