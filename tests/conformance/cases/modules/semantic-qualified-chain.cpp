/* cf-test
purpose = "Initialize a static class template member from a member of another specialization."
clauses = ["module.reach", "temp.dep", "temp.inst"]
units = ["units/semantic_qualified_chain.cppm"]
mode = "run"
result = 42
*/
import semantic_qualified_chain;
int main() { return 36 + Inner<int>::n; }
