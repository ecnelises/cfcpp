/* cf-test
purpose = "Honor a default reference on a method defined in the primary interface."
clauses = ["module.unit", "module.import", "dcl.fct.default"]
mode = "run"
result = 42
units = ["units/semantic_part_method_ref_0.cppm","units/semantic_part_method_ref.cppm"]
*/
import semantic_part_method_ref;

int main() {
  Item i;
  return i.inc();
}
