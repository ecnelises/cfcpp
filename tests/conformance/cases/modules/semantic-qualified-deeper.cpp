/* cf-test
purpose = "Keep the qualifier expansion distinct from the inner expansion over the whole pack."
clauses = ["module.reach", "temp.dep", "temp.inst", "temp.variadic"]
units = ["units/semantic_qualified_deeper.cppm"]
mode = "run"
result = 42
*/
import semantic_qualified_deeper;
int main() { return 36 + sizes<short, int, char>(); }
