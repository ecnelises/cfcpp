/* cf-test
purpose = "Observe mutations through a default pointer to const."
clauses = ["module.unit", "module.import", "dcl.fct.default"]
mode = "run"
result = 42
units = ["units/semantic_part_ptr_qual_0.cppm","units/semantic_part_ptr_qual.cppm"]
*/
import semantic_part_ptr_qual;

int main() {
  ++n;
  return get();
}
