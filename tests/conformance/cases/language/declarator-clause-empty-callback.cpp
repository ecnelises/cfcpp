/* cf-test
purpose = "Adjust a grouped nullary function parameter to a pointer."
clauses = ["dcl.ambig.res", "dcl.fct"]
mode = "run"
result = 42
*/
struct N {
  int i;
};
struct X {
  N n;
};
template <class, class> constexpr bool same = false;
template <class T> constexpr bool same<T, T> = true;
int main() {
  X f(N(g()));
  static_assert(same<decltype(f), X(N (*)())>);
  return 42;
}
