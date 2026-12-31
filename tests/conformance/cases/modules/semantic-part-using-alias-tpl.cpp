/* cf-test
purpose = "Preserve the identity of an alias template introduced from an interface partition."
clauses = ["module.unit", "module.import", "namespace.udecl"]
mode = "run"
result = 42
units = ["units/semantic_part_using_alias_tpl_0.cppm","units/semantic_part_using_alias_tpl.cppm"]
*/
import semantic_part_using_alias_tpl;

int main() { return X<int>(42); }
