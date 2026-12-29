/* cf-test
purpose = "An alias of the enclosing class qualifies a width."
clauses = ["module.import", "temp.local", "class.bit"]
units = ["units/semantic_class_binding_bit_alias.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_bit_alias;
int main() {
  X<int> x{};
  x.a = 42;
  return x.a;
}
