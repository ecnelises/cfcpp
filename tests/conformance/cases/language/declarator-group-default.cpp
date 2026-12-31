/* cf-test
purpose = "Keep a braced initializer in a grouped function's default argument."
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
  int(pick(int n = A{42}.n));
  static_assert(same_type<decltype(pick), int(int)>);
  return 42;
}
