/* cf-test
purpose = "Do not equate an empty argument pack with one fixed element."
clauses = ["module.import", "temp.variadic", "temp.constr.order"]
units = ["units/semantic_order_pack_bad_empty.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_order_pack_bad_empty;
int main() {
  return choose(0); // cf-fail
}
