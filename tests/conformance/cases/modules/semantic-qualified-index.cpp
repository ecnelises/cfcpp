/* cf-test
purpose = "Select the member qualifier with an indexed type argument inside the class specialization."
clauses = ["module.reach", "temp.dep", "temp.inst", "temp.variadic"]
years = [26]
units = ["units/semantic_qualified_index.cppm"]
mode = "run"
result = 42
*/
import semantic_qualified_index;
int main() { return 38 + count<char, int>(); }
