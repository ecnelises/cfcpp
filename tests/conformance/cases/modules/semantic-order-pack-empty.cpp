/* cf-test
purpose = "Ordering can compare an expanded empty size list against an explicit empty list."
clauses = ["module.import", "temp.variadic", "temp.constr.order"]
units = ["units/semantic_order_pack_empty.cppm"]
mode = "run"
result = 42
*/
import semantic_order_pack_empty;
int main() { return choose(0); }
