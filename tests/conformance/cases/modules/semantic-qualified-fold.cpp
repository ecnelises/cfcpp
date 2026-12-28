/* cf-test
purpose = "Associate a nested class type in a size query with the enclosing pack expansion."
clauses = ["module.reach", "temp.dep", "temp.inst", "temp.variadic"]
units = ["units/semantic_qualified_fold.cppm"]
mode = "run"
result = 42
*/
import semantic_qualified_fold;
static_assert(sizes<>() == 0);
int main() { return 36 + sizes<short, int>(); }
