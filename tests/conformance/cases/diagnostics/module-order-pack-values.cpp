/* cf-test
purpose = "Arithmetic in each element must not erase a different constant argument."
clauses = ["module.import", "temp.variadic", "temp.constr.order"]
units = ["units/semantic_order_pack_bad_values.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_order_pack_bad_values;
int main() {
  return choose(0); // cf-fail
}
