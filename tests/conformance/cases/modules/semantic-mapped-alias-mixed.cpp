/* cf-test
purpose = "Map an imported alias to a fixed size independently of the overload declared by the importer."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_mapped_alias_mixed.cppm"]
mode = "run"
result = 42
*/
import semantic_mapped_alias_mixed;
template<class T>
  requires S<X<T, 4>>
int choose(T value_arg) {
  return 1;
}
template<class T>
  requires(S<Y<T, int>> && true)
int choose(T value_arg) {
  return 42;
}
int main() { return choose(0); }
