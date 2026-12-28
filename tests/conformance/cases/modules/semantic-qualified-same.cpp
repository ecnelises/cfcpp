/* cf-test
purpose = "Distinguish two overload constraints that compare the same dependent data member."
clauses = ["module.reach", "temp.dep", "temp.inst"]
units = ["units/semantic_qualified_same.cppm"]
mode = "run"
result = 42
*/
import semantic_qualified_same;
int main() { return test(1) + test('X'); }
