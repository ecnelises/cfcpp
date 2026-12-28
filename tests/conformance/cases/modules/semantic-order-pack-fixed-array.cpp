/* cf-test
purpose = "A nonexpanded array argument is a complete type pattern in a concept-id."
clauses = ["module.import", "temp.constr.order", "dcl.array"]
units = ["units/semantic_order_pack_fixed_array.cppm"]
mode = "run"
result = 42
*/
import semantic_order_pack_fixed_array;
int main() { return choose(0); }
