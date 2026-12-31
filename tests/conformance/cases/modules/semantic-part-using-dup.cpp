/* cf-test
purpose = "Repeat an exported introduction already visible from the partition."
clauses = ["module.unit", "module.import", "namespace.udecl"]
mode = "run"
result = 42
units = ["units/semantic_part_using_dup_0.cppm","units/semantic_part_using_dup.cppm"]
*/
import semantic_part_using_dup;

int main() { return f(40); }
