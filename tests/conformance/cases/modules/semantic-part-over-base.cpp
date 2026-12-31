/* cf-test
purpose = "Keep an inherited surrogate viable when the derived call operator cannot accept the argument."
clauses = ["module.unit", "module.import", "over.call.object"]
mode = "run"
result = 42
units = ["units/semantic_part_over_base_0.cppm","units/semantic_part_over_base.cppm"]
*/
import semantic_part_over_base;

int main() {
  B b;
  return b(40);
}
