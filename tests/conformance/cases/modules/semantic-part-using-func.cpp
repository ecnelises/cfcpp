/* cf-test
purpose = "Export an unqualified function name from an interface partition."
clauses = ["module.unit", "module.import", "namespace.udecl"]
mode = "run"
result = 42
units = ["units/semantic_part_using_func_0.cppm","units/semantic_part_using_func.cppm"]
*/
import semantic_part_using_func;

int main() { return f(40); }
