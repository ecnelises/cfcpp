/* cf-test
purpose = "Use earlier defaulted types and values when comparing an imported atomic mapping."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_mapped_default_chain.cppm"]
mode = "run"
result = 42
*/
import semantic_mapped_default_chain;
int main() { return choose(0); }
