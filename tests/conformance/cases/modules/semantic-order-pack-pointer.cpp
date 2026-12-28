/* cf-test
purpose = "Compare expanded pointer types against an explicit concept argument list."
clauses = ["module.import", "temp.variadic", "temp.constr.order"]
units = ["units/semantic_order_pack_pointer.cppm"]
mode = "run"
result = 42
*/
import semantic_order_pack_pointer;
int main() { return choose(0); }
