/* cf-test
purpose = "Continue with a member initializer after two expanded base initializers."
clauses = ["temp.variadic", "class.base.init"]
mode = "run"
result = 42
*/
struct A {
  int n;
  A(int x) : n(x) {}
};
struct B {
  int m;
  B(int x) : m(x) {}
};
template <class... Bases> struct Tagged : Bases... {
  int value;
  template <class... Values>
  Tagged(int n, Values... vs) : Bases(vs)..., value(n) {}
};
int main() {
  Tagged<A, B> obj(12, 10, 20);
  return obj.n + obj.m + obj.value;
}
