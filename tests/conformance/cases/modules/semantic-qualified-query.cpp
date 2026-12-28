/* cf-test
purpose = "Use an unevaluated non-static data member of a dependent class in a size query."
clauses = ["module.reach", "temp.dep", "temp.inst"]
units = ["units/semantic_qualified_query.cppm"]
mode = "run"
result = 42
*/
import semantic_qualified_query;
int main() { return 38 + width<int>(); }
