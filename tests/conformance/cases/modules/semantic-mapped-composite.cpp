/* cf-test
purpose = "Compose several imported concepts before ordering the local overload set."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_mapped_composite.cppm"]
mode = "run"
result = 42
*/
import semantic_mapped_composite;
template<class T>
  requires Positive<4>
int choose(T value_arg) {
  return 1;
}
template<class T>
  requires(Outer<int> && true)
int choose(T value_arg) {
  return 42;
}
int main() { return choose(0); }
