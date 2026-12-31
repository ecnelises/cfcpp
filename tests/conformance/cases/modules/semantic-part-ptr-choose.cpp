/* cf-test
purpose = "Evaluate a conditional pointer default when the call takes place."
clauses = ["module.unit", "module.import", "dcl.fct.default"]
mode = "run"
result = 42
units = ["units/semantic_part_ptr_choose_0.cppm","units/semantic_part_ptr_choose.cppm"]
*/
import semantic_part_ptr_choose;

int main() {
  select = 1;
  return read();
}
