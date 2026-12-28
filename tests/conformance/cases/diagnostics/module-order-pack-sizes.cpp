/* cf-test
purpose = "Do not order different final elements of a pack of sizes."
clauses = ["module.import", "temp.variadic", "temp.constr.order"]
units = ["units/semantic_order_pack_bad_sizes.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_order_pack_bad_sizes;
int main() {
  return choose(0); // cf-fail
}
