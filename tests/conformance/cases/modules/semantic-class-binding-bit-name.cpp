/* cf-test
purpose = "An unqualified constant supplies the width of a member bit-field."
clauses = ["module.import", "temp.local", "class.bit"]
units = ["units/semantic_class_binding_bit_name.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_bit_name;
int main() {
  X<int> x{};
  x.a = 42;
  return x.a;
}
