/* cf-test
purpose = "Import a class prefix that expands to a single function parameter."
clauses = ["module.import", "temp.mem", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_member_pair_single.cppm"]
mode = "run"
result = 42
*/
import semantic_member_pair_single;
int main() { return Left<int>{}.f(1, Pair<int, short>{}); }
