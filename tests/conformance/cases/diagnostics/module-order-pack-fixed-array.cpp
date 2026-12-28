/* cf-test
purpose = "The size of a fixed array in a concept mapping includes every element."
clauses = ["module.import", "temp.variadic", "temp.constr.order"]
units = ["units/semantic_order_pack_bad_fixed_array.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_order_pack_bad_fixed_array;
int main() {
  return choose(0); // cf-fail
}
