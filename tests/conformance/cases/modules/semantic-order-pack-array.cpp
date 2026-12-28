/* cf-test
purpose = "Keep fixed array dimensions in expanded type arguments to a concept."
clauses = ["module.import", "temp.variadic", "temp.constr.order"]
units = ["units/semantic_order_pack_array.cppm"]
mode = "run"
result = 42
*/
import semantic_order_pack_array;
int main() { return choose(0); }
