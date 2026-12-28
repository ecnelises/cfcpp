/* cf-test
purpose = "Splice fixed argument types into the imported mapping in order."
clauses = ["module.import", "temp.variadic", "temp.constr.order"]
units = ["units/semantic_order_pack_types.cppm"]
mode = "run"
result = 42
*/
import semantic_order_pack_types;
int main() { return choose(0); }
