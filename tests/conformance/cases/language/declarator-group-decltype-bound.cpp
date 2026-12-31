/* cf-test
purpose = "Accept an expression containing braces in an array bound."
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
  int(v[sizeof(A{0})]);
  static_assert(same_type<decltype(v), int[sizeof(int)]>);
  return 42;
}
