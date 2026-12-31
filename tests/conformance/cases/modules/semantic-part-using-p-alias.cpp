/* cf-test
purpose = "Follow a local namespace alias to the target of an exported using-declaration."
clauses = ["module.unit", "module.import", "namespace.udecl"]
mode = "run"
result = 42
units = ["units/semantic_part_using_p_alias_0.cppm","units/semantic_part_using_p_alias.cppm"]
*/
import semantic_part_using_p_alias;

int main() { return f(40); }
