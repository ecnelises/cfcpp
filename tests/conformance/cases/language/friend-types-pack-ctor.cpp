/* cf-test
purpose = "Access a private constructor from an expanded friend."
clauses = ["class.friend", "temp.variadic", "class.access.general"]
mode = "run"
result = 42
years = [26]
*/
template <class... Ts> class X {
  friend Ts...;
  int n;
  X(int i) : n(i) {}
};
struct A {
  static int get() { return X<A>(42).n; }
};
int main() { return A::get(); }
