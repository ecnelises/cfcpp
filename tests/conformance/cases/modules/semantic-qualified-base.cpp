/* cf-test
purpose = "Find an inherited static member of a dependent class through its base."
clauses = ["module.reach", "temp.dep", "temp.inst"]
units = ["units/semantic_qualified_base.cppm"]
mode = "run"
result = 42
*/
import semantic_qualified_base;
int main() { return 38 + count<int>(); }
