/* cf-test
purpose = "Substitute a bound type into a constant parameter of an imported class template."
clauses = ["module.import", "temp.param", "temp.arg.nontype"]
units = ["units/semantic_value_parameter.cppm"]
mode = "run"
result = 42
*/
import semantic_value_parameter;
static_assert(Number<int, 40>::value == 40);
static_assert(Number<unsigned char, 2>::value == 2);
int main() { return Number<int, 42>::value; }
