/* cf-test
purpose = "Allow grouping around both the function name and its parameter list."
clauses = ["stmt.ambig"]
mode = "run"
result = 42
*/
template<class, class> constexpr bool same_type = false;
template<class T> constexpr bool same_type<T, T> = true;

int main() {
  int((pick)(int n));
  static_assert(same_type<decltype(pick), int(int)>);
  return 42;
}
