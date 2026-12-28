/* cf-test
purpose = "Keep a class pack length fixed while expanding a member parameter pack."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_member_pair_count.cppm"]
mode = "run"
result = 42
*/
import semantic_member_pair_count;
int main() { return X<1, 2>{}.check(Cell<2, int>{13}, Cell<2, short>{29}); }
