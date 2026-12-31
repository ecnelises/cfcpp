/* cf-test
purpose = "Keep the original declaration identity when the primary provides the definition before exporting the name."
clauses = ["module.unit", "module.import", "namespace.udecl"]
mode = "run"
result = 42
units = ["units/semantic_part_using_decl_0.cppm","units/semantic_part_using_decl.cppm"]
*/
import semantic_part_using_decl;

int main() { return f(40); }
