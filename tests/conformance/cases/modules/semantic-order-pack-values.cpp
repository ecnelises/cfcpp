/* cf-test
purpose = "Convert the arithmetic result of each expanded argument during ordering."
clauses = ["module.import", "temp.variadic", "temp.constr.order"]
units = ["units/semantic_order_pack_values.cppm"]
mode = "run"
result = 42
*/
import semantic_order_pack_values;
int main() { return choose(0); }
