/* cf-test
purpose = "Follow the original function through an intermediate using-declaration in the partition."
clauses = ["module.unit", "module.import", "namespace.udecl"]
mode = "run"
result = 42
units = ["units/semantic_part_using_chain_0.cppm","units/semantic_part_using_chain.cppm"]
*/
import semantic_part_using_chain;

int main() { return f(40); }
