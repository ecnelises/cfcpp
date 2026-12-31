/* cf-test
purpose = "Treat a numeric suffix after a parenthesized name as a direct initializer."
clauses = ["stmt.ambig"]
mode = "run"
result = 42
*/
template<class, class> constexpr bool same_type = false;
template<class T> constexpr bool same_type<T, T> = true;

int main() {
  int(v)(42);
  static_assert(same_type<decltype(v), int>);
  return 42;
}
