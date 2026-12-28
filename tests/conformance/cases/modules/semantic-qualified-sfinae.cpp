/* cf-test
purpose = "Make a missing dependent member unsatisfied and retain a valid requirement in the same image."
clauses = ["module.reach", "temp.dep", "temp.inst"]
units = ["units/semantic_qualified_sfinae.cppm"]
mode = "run"
result = 42
*/
import semantic_qualified_sfinae;
static_assert(!Has<int> && Good<int>);
int main() { return 42; }
