/* cf-test
purpose = "Lookup through a nested dependent type alias after instantiating its class."
clauses = ["module.reach", "temp.dep", "temp.inst"]
units = ["units/semantic_qualified_nested.cppm"]
mode = "run"
result = 42
*/
import semantic_qualified_nested;
int main() { return 38 + count<int>(); }
