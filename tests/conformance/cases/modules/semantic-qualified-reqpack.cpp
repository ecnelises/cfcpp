/* cf-test
purpose = "Read both closing angle brackets before scanning the ellipsis of a concept fold."
clauses = ["module.reach", "temp.dep", "temp.inst", "temp.variadic"]
units = ["units/semantic_qualified_reqpack.cppm"]
mode = "run"
result = 42
*/
import semantic_qualified_reqpack;
static_assert(All<> && All<int, char>);
int main() { return 42; }
