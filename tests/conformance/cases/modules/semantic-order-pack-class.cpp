/* cf-test
purpose = "Normalize each expanded class specialization before ordering imported constraints."
clauses = ["module.import", "temp.variadic", "temp.constr.order"]
units = ["units/semantic_order_pack_class.cppm"]
mode = "run"
result = 42
*/
import semantic_order_pack_class;
int main() { return choose(0); }
