/* cf-test
purpose = "Distinguish the enclosing substitution from the inner parameter at position zero."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
*/
template <class T, template <class U, T, U> class F> struct A {
  int get() { return F<T, 2, 40>::value; }
};
template <class V, int I, V J> struct B {
  static constexpr int value = I + J;
};
int main() { return A<int, B>{}.get(); }
