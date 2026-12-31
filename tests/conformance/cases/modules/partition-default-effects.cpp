/* cf-test
purpose = "Evaluate the partition's default expression separately at each call."
clauses = ["module.import", "dcl.fct.default"]
mode = "run"
result = 42
units = ["units/part_defaults_effects_core.cppm","units/part_defaults_effects.cppm"]
*/
import part_defaults_effects;

int main() {
  int a = read();
  int b = read();
  return a == 21 && b == 22 ? 42 : 0;
}
