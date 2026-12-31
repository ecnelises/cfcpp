/* cf-test
purpose = "Prefer the viable call operator over the inherited pointer conversion."
clauses = ["module.unit", "module.import", "over.call.object"]
mode = "run"
result = 42
units = ["units/semantic_part_overload_0.cppm","units/semantic_part_overload.cppm"]
*/
import semantic_part_overload;

int main() {
  B b;
  return b(1);
}
