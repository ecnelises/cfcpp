/* cf-test
purpose = "Bind an introduction to a function defined by an intermediate partition."
clauses = ["module.unit", "module.import", "namespace.udecl"]
mode = "run"
result = 42
units = ["units/semantic_part_using_trans_decl_0.cppm","units/semantic_part_using_trans_decl_1.cppm","units/semantic_part_using_trans_decl.cppm"]
*/
import semantic_part_using_trans_decl;

int main() { return f(40); }
