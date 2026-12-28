/* cf-test
purpose = "Array bounds in an expanded mapping affect atomic identity."
clauses = ["module.import", "temp.variadic", "temp.constr.order"]
units = ["units/semantic_order_pack_bad_array.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_order_pack_bad_array;
int main() {
  return choose(0); // cf-fail
}
