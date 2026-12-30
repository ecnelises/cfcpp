/* cf-test
purpose = "Call a member template with an inherited constant in an out-of-class definition."
clauses = ["temp.arg.nontype"]
mode = "run"
result = 42
*/
struct B {
  enum Choice { no, yes };
  static constexpr int val = 42;
  using I = int;
  static int f() { return 42; }
};
struct D : B {
  template<Choice V> int f() const { return V == yes ? 42 : 0; }
  int call() const;
};
int D::call() const { return f<B::B::yes>(); }
int main() { return D{}.call(); }
