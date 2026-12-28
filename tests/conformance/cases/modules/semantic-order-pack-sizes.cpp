/* cf-test
purpose = "Order a concept-id with several expanded sizeof arguments against their explicit values."
clauses = ["module.import", "temp.variadic", "temp.constr.order"]
units = ["units/semantic_order_pack_sizes.cppm"]
mode = "run"
result = 42
*/
import semantic_order_pack_sizes;
int main() { return choose(0); }
