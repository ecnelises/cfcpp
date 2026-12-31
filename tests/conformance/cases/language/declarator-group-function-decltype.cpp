/* cf-test
purpose = "Treat decltype as a valid parameter specifier."
clauses = ["stmt.ambig"]
mode = "run"
result = 42
*/
struct A {
  int n;
};

template<class, class> constexpr bool same_type = false;
template<class T> constexpr bool same_type<T, T> = true;

int main() {
  int(pick(decltype(A{}.n)));
  static_assert(same_type<decltype(pick), int(int)>);
  return 42;
}
