/* cf-test
purpose = "Resolve a partition alias to its original underlying type in the client."
clauses = ["module.unit", "module.import", "namespace.udecl"]
mode = "run"
result = 42
units = ["units/semantic_part_using_alias_0.cppm","units/semantic_part_using_alias.cppm"]
*/
import semantic_part_using_alias;

int main() { return X(42); }
