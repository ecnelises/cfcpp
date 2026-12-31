/* cf-test
purpose = "Call a derived object through a conversion to a function pointer declared in a partition."
clauses = ["module.unit", "module.import", "over.call.object"]
mode = "run"
result = 42
units = ["units/semantic_part_inherited_0.cppm","units/semantic_part_inherited.cppm"]
*/
import semantic_part_inherited;

int main() {
  Derived d;
  return d(41);
}
