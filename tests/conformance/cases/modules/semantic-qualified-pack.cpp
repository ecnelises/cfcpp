/* cf-test
purpose = "Associate the pack in a qualified member with the enclosing fold expression."
clauses = ["module.reach", "temp.dep", "temp.inst", "temp.variadic"]
units = ["units/semantic_qualified_pack.cppm"]
mode = "run"
result = 42
*/
import semantic_qualified_pack;
int main() { return 36 + sum<short, int>(); }
