/* cf-test
purpose = "Global lookup bypasses the dependent static member."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr"]
units = ["units/semantic_static_mapping_global_literal.cppm"]
mode = "run"
result = 42
*/
import semantic_static_mapping_global_literal;
int main() { return X<4>{}.f(); }
