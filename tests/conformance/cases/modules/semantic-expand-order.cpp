/* cf-test
purpose = "Preserve expansion positions when comparing a mapped alias from a declaration image against a class template-id."
clauses = ["temp.variadic", "module.import", "temp.alias", "temp.constr.atomic"]
units = ["units/semantic_expand_order.cppm"]
mode = "run"
result = 42
*/
import semantic_expand_order;
template<class T>
  requires Good<Box<T *, int *>>
int choose(T) {
  return 1;
}
template<class T>
  requires(Good<Alias<T, int>> && true)
int choose(T) {
  return 42;
}
int main() { return choose(1); }
