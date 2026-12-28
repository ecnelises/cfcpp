/* cf-test
purpose = "Convert dependent constant defaults after binding the earlier parameters."
clauses = ["module.import", "temp.param", "temp.arg.nontype"]
units = ["units/semantic_value_default.cppm"]
mode = "run"
result = 42
*/
import semantic_value_default;
static_assert(total<int> == 42 && total<int, 3> == 5);
int main() { return total<short>; }
