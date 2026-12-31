/* cf-test
purpose = "Use the same object on repeated calls with a default reference."
clauses = ["module.unit", "module.import", "dcl.fct.default"]
mode = "run"
result = 42
units = ["units/semantic_part_ref_mut_0.cppm","units/semantic_part_ref_mut.cppm"]
*/
import semantic_part_ref_mut;

int main() {
  next();
  return next();
}
