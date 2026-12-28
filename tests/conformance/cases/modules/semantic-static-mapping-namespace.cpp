/* cf-test
purpose = "Namespace qualification resolves the same object with and without a leading scope operator."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr"]
units = ["units/semantic_static_mapping_namespace.cppm"]
mode = "run"
result = 42
*/
import semantic_static_mapping_namespace;
int main() { return X<4>{}.f(); }
