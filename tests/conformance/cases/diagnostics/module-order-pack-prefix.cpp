/* cf-test
purpose = "The fixed prefix is part of the mapping as well as the expanded tail."
clauses = ["module.import", "temp.variadic", "temp.constr.order"]
units = ["units/semantic_order_pack_bad_prefix.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_order_pack_bad_prefix;
int main() {
  return choose(0); // cf-fail
}
