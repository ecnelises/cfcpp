/* cf-test
purpose = "Introduce the original overload through two successive re-exported interface partitions."
clauses = ["module.unit", "module.import", "namespace.udecl"]
mode = "run"
result = 42
units = ["units/semantic_part_using_chain_three_0.cppm","units/semantic_part_using_chain_three_1.cppm","units/semantic_part_using_chain_three.cppm"]
*/
import semantic_part_using_chain_three;

int main() { return f(40); }
