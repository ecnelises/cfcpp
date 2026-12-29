/* cf-test
purpose = "A dependent bit-field width uses the current template-id."
clauses = ["module.import", "temp.local", "class.bit"]
units = ["units/semantic_class_binding_bit_width.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_bit_width;
int main() {
  X<int> x{};
  x.a = 42;
  return x.a;
}
