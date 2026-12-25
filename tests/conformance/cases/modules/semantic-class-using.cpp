/* cf-test
purpose = "Round-trip inherited constructors and member using-declarations through semantic module interfaces."
clauses = ["module.interface", "namespace.udecl", "class.inhctor.init"]
mode = "run"
result = 42
units = ["units/semantic_class_using.cppm"]
*/
import semantic_class_using;

int main() {
  Derived d1(5);
  Derived d2(4, 6);
  if (d1.x != 8 || d2.x != 10)
    return 1;
  return d1.read() + d1.calc(2) + d2.calc(3, 1) + d2.x;
}
