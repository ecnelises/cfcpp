/* cf-test
purpose = "A dependent size and a fixed constant stay distinct even when they agree at the call."
clauses = ["module.import", "temp.variadic", "temp.constr.order"]
units = ["units/semantic_order_pack_bad_mixed.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_order_pack_bad_mixed;
int main() {
  return choose(0); // cf-fail
}
