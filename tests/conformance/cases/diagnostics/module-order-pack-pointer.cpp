/* cf-test
purpose = "Keep qualification inside the pointer type after expanding a type pack."
clauses = ["module.import", "temp.variadic", "temp.constr.order"]
units = ["units/semantic_order_pack_bad_pointer.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_order_pack_bad_pointer;
int main() {
  return choose(0); // cf-fail
}
