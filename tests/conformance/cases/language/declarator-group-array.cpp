/* cf-test
purpose = "Preserve the array type of a grouped block declaration."
clauses = ["stmt.ambig"]
mode = "run"
result = 42
*/
template<class, class> constexpr bool same_type = false;
template<class T> constexpr bool same_type<T, T> = true;

int main() {
  int(v[2]);
  static_assert(same_type<decltype(v), int[2]>);
  return 42;
}
