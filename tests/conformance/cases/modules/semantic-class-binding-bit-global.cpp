/* cf-test
purpose = "A globally qualified current specialization supplies the bit-field width."
clauses = ["module.import", "temp.local", "class.bit"]
units = ["units/semantic_class_binding_bit_global.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_bit_global;
int main() {
  X<int> x{};
  x.a = 42;
  return x.a;
}
