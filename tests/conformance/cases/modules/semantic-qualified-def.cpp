/* cf-test
purpose = "Evaluate a default constant template argument from the static member of a dependent class."
clauses = ["module.reach", "temp.dep", "temp.inst"]
units = ["units/semantic_qualified_def.cppm"]
mode = "run"
result = 42
*/
import semantic_qualified_def;
int main() { return 40 + count<short>(); }
