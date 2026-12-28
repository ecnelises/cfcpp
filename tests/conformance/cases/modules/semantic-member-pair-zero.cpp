/* cf-test
purpose = "Preserve the empty class and member expansion case across a module boundary."
clauses = ["module.import", "temp.mem", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_member_pair_zero.cppm"]
mode = "run"
result = 42
*/
import semantic_member_pair_zero;
int main() { return Left<>{}.f(); }
