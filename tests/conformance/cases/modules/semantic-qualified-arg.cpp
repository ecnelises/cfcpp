/* cf-test
purpose = "Expand accesses to the member of each class as arguments of a call."
clauses = ["module.reach", "temp.dep", "temp.inst", "temp.variadic"]
units = ["units/semantic_qualified_arg.cppm"]
mode = "run"
result = 42
*/
import semantic_qualified_arg;
int main() { return 36 + sum<short, int>(); }
