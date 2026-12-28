/* cf-test
purpose = "Different arguments to a nested class template still produce distinct type packs."
clauses = ["module.import", "temp.variadic", "temp.constr.order"]
units = ["units/semantic_order_pack_bad_class.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_order_pack_bad_class;
int main() {
  return choose(0); // cf-fail
}
