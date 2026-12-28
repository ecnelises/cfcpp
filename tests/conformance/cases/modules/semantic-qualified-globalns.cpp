/* cf-test
purpose = "Keep global qualification on a member of a template in another namespace."
clauses = ["module.reach", "temp.dep", "temp.inst", "temp.variadic"]
units = ["units/semantic_qualified_globalns.cppm"]
mode = "run"
result = 42
*/
import semantic_qualified_globalns;
int main() { return 38 + nested::get<int>(); }
