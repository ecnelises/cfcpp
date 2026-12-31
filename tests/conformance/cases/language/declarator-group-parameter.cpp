/* cf-test
purpose = "Allow several pairs of parentheses around a parameter name."
clauses = ["dcl.ambig.res", "dcl.fct"]
mode = "run"
result = 42
*/
template<class, class> constexpr bool same_type = false;
template<class T> constexpr bool same_type<T, T> = true;

int main() {
  int fn(int((n)));
  static_assert(same_type<decltype(fn), int(int)>);
  return 42;
}
