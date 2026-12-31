/* cf-test
purpose = "Import two ordinary overloads from the same partition through one using-declaration."
clauses = ["module.unit", "module.import", "namespace.udecl"]
mode = "run"
result = 42
units = ["units/semantic_part_using_multi_0.cppm","units/semantic_part_using_multi.cppm"]
*/
import semantic_part_using_multi;

int main() { return f(10) + f(15, 15); }
