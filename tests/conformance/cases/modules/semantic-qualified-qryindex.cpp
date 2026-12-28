/* cf-test
purpose = "Use a pack-index-specifier as the operand of a type query."
clauses = ["module.reach", "temp.dep", "temp.inst", "temp.variadic", "dcl.type.pack.index"]
years = [26]
units = ["units/semantic_qualified_qryindex.cppm"]
mode = "run"
result = 42
*/
import semantic_qualified_qryindex;
int main() { return 38 + read<char, int>(); }
