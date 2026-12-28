/* cf-test
purpose = "Check an imported non-type expression against each enclosing value."
clauses = ["module.import", "temp.mem", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_member_pair_expression.cppm"]
mode = "run"
result = 42
*/
import semantic_member_pair_expression;
int main() { return X<0, 1>{}.check(Cell<1, int>{13}, Cell<2, short>{29}); }
