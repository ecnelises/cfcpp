/* cf-test
purpose = "Pass a consumer reference through the dependent parameter type of an imported function."
clauses = ["module.import", "temp.param", "temp.arg.nontype"]
units = ["units/semantic_value_reference.cppm"]
mode = "run"
result = 42
*/
import semantic_value_reference;
constexpr int key = 42;
static_assert(read<const int, key>() == 42);
int main() { return read<const int, key>(); }
