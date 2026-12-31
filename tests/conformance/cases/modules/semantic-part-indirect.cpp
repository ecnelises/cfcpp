/* cf-test
purpose = "Find an inherited surrogate through two base classes and an alias in the base."
clauses = ["module.unit", "module.import", "over.call.object"]
mode = "run"
result = 42
units = ["units/semantic_part_indirect_0.cppm","units/semantic_part_indirect.cppm"]
*/
import semantic_part_indirect;

int main() {
  const D d{};
  return d(40);
}
