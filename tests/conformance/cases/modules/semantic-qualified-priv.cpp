/* cf-test
purpose = "Reject access to a private static data member within a dependent requirement."
clauses = ["module.reach", "temp.dep", "temp.inst"]
units = ["units/semantic_qualified_priv.cppm"]
mode = "run"
result = 42
*/
import semantic_qualified_priv;
static_assert(!Readable<int>);
int main() { return 42; }
