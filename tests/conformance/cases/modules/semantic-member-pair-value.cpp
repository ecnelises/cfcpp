/* cf-test
purpose = "Match the canonical constant arguments in a class pack after import."
clauses = ["module.import", "temp.mem", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_member_pair_value.cppm"]
mode = "run"
result = 42
*/
import semantic_member_pair_value;
int main() { return X<1, 2>{}.check(Cell<1, int>{13}, Cell<2, short>{29}); }
