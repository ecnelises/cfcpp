/* cf-test
purpose = "A fixed prefix precedes the forwarded type pack during mapping composition."
clauses = ["module.import", "temp.variadic", "temp.constr.order"]
units = ["units/semantic_order_pack_prefix.cppm"]
mode = "run"
result = 42
*/
import semantic_order_pack_prefix;
int main() { return choose(0); }
