/* cf-test
purpose = "An empty joint expansion keeps one parameter of empty list type."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_member_list_empty.cppm"]
mode = "run"
result = 42
*/
import semantic_member_list_empty;
int main() { return Left<>{}.f(List<>{}); }
