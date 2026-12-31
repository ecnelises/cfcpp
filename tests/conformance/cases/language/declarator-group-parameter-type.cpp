/* cf-test
purpose = "Keep a function type when the parenthesized name denotes a class."
clauses = ["dcl.ambig.res", "dcl.fct"]
mode = "run"
result = 42
*/
struct A {
  int n;
};

template<class, class> constexpr bool same_type = false;
template<class T> constexpr bool same_type<T, T> = true;

int main() {
  int fn(int((A)));
  static_assert(same_type<decltype(fn), int(int (*)(A))>);
  return 42;
}
