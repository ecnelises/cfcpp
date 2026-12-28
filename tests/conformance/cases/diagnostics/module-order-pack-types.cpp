/* cf-test
purpose = "Keep the position of each type in a concrete pack mapping."
clauses = ["module.import", "temp.variadic", "temp.constr.order"]
units = ["units/semantic_order_pack_bad_types.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_order_pack_bad_types;
int main() {
  return choose(0); // cf-fail
}
