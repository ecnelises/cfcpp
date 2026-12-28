/* cf-test
purpose = "Use the right position for each of two independent dependent parameter types."
clauses = ["module.import", "temp.param", "temp.arg.nontype"]
units = ["units/semantic_value_earlier.cppm"]
mode = "run"
result = 42
*/
import semantic_value_earlier;
static_assert(add<int, unsigned, 40> == 42);
int main() { return add<int, unsigned, 40>; }
