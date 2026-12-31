/* cf-test
purpose = "A pointer default using a hidden name does not export the name."
clauses = ["module.unit", "module.import", "dcl.fct.default"]
mode = "diagnose"
units = ["units/semantic_part_ptr_hidden_0.cppm","units/semantic_part_ptr_hidden.cppm"]
code = "E.lookup.name"
*/
import semantic_part_ptr_hidden;

int main() {
  return seed; // cf-fail
}
