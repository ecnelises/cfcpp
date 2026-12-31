/* cf-test
purpose = "Accumulate three default arguments across two partitions and the primary."
clauses = ["module.unit", "module.import", "dcl.fct.default"]
mode = "run"
result = 42
units = ["units/semantic_part_chain_0.cppm","units/semantic_part_chain_1.cppm","units/semantic_part_chain.cppm"]
*/
import semantic_part_chain;
int main() { return sum(); }
