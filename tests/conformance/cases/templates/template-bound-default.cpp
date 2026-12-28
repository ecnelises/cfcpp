/* cf-test
purpose = "Bind a constant parameter type and its default using two enclosing arguments."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
*/
template <int I> struct B {
  static constexpr int value = I;
};
template <class T, T N, template <T = N> class F> struct A {
  int get() { return F<>::value; }
};
int main() { return A<int, 42, B>{}.get(); }
