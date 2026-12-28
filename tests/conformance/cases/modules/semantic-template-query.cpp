/* cf-test
purpose = "Evaluate alignment and size through aliases and nested dependent specializations."
clauses = ["module.interface", "module.import", "expr.sizeof", "expr.alignof"]
units = ["units/semantic_template_query.cppm"]
mode = "run"
result = 42
*/
import semantic_template_query;
static_assert(Correct<int> && Correct<double>);
static_assert(size<short>() == 24 && size<int>() == 48);
int main() { return size<char>() + 30; }
