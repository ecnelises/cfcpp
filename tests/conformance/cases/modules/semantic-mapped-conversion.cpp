/* cf-test
purpose = "Compare imported constant arguments after conversion to a dependent declared type."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_mapped_conversion.cppm"]
mode = "run"
result = 42
*/
import semantic_mapped_conversion;
template<class T>
  requires Good<short, 4>
int choose(T value_arg) {
  return 1;
}
template<class T>
  requires(Via<int> && true)
int choose(T value_arg) {
  return 42;
}
int main() { return choose(0); }
