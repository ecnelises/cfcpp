/* cf-test
purpose = "Preserve an ellipsis in a grouped parameter list."
clauses = ["stmt.ambig"]
mode = "run"
result = 42
*/
template<class, class> constexpr bool same_type = false;
template<class T> constexpr bool same_type<T, T> = true;

int main() {
  int(pick(...));
  static_assert(same_type<decltype(pick), int(...)>);
  return 42;
}
