/* cf-test
purpose = "Use omitted and explicit arguments when forming two member qualifiers."
clauses = ["module.reach", "temp.dep", "temp.inst"]
units = ["units/semantic_qualified_defaulted.cppm"]
mode = "run"
result = 42
*/
import semantic_qualified_defaulted;
int main() { return 36 + count<short>(); }
