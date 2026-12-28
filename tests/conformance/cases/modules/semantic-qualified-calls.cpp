/* cf-test
purpose = "Call a static member of the bound specialization."
clauses = ["module.reach", "temp.dep", "temp.inst"]
units = ["units/semantic_qualified_calls.cppm"]
mode = "run"
result = 42
*/
import semantic_qualified_calls;
int main() { return 38 + count<int>(); }
