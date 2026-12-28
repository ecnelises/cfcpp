/* cf-test
purpose = "Compare a mixed fixed and symbolic size expansion after import."
clauses = ["module.import", "temp.variadic", "temp.constr.order"]
units = ["units/semantic_order_pack_mixed.cppm"]
mode = "run"
result = 42
*/
import semantic_order_pack_mixed;
int main() { return choose(0); }
