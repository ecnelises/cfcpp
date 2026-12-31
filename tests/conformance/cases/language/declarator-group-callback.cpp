/* cf-test
purpose = "Declare a function taking a pointer to another function."
clauses = ["stmt.ambig"]
mode = "run"
result = 42
*/
template<class, class> constexpr bool same_type = false;
template<class T> constexpr bool same_type<T, T> = true;

int main() {
  int(pick(int (*p)(int)));
  static_assert(same_type<decltype(pick), int(int (*)(int))>);
  return 42;
}
