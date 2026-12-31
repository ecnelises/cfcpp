/* cf-test
purpose = "An exported using-declaration remains bound when the primary later defines the function."
clauses = ["module.unit", "module.import", "namespace.udecl"]
mode = "run"
result = 42
units = ["units/semantic_part_using_decl_after_0.cppm","units/semantic_part_using_decl_after.cppm"]
*/
import semantic_part_using_decl_after;

int main() { return f(40); }
