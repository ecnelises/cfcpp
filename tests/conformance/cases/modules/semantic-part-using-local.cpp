/* cf-test
purpose = "Combine a function in the primary with an introduced partition overload."
clauses = ["module.unit", "module.import", "namespace.udecl"]
mode = "run"
result = 42
units = ["units/semantic_part_using_local_0.cppm","units/semantic_part_using_local.cppm"]
*/
import semantic_part_using_local;

int main() { return f(10) + f(12, 18); }
