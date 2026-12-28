/* cf-test
purpose = "Substitute a computed constant argument before selecting the static member."
clauses = ["module.reach", "temp.dep", "temp.inst"]
units = ["units/semantic_qualified_fixed.cppm"]
mode = "run"
result = 42
*/
import semantic_qualified_fixed;
int main() { return count<40>(); }
