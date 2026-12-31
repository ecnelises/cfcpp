/* cf-test
purpose = "Distinguish two overloads declared by one macro expansion in the partition."
clauses = ["module.unit", "module.import", "namespace.udecl"]
mode = "run"
result = 42
units = ["units/semantic_part_using_macros_0.cppm","units/semantic_part_using_macros.cppm"]
*/
import semantic_part_using_macros;

int main() { return f(8) + f(12, 20); }
