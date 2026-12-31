/* cf-test
purpose = "Use a variable template in imported concepts, constraints and constexpr selection."
clauses = ["module.interface", "temp.constr", "stmt.if"]
units = ["units/semantic_value_predicate.cppm"]
mode = "run"
result = 42
*/
import semantic_value_predicate;
static_assert(!Wide<char> && Wide<int>);
static_assert(choose<char>() == 7 && choose<int>() == 42);
static_assert(paired<int>() == 42);
int main() { return large_only(1); }
