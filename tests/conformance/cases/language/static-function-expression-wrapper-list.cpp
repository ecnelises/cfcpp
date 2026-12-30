/* cf-test
purpose = "Pass a function lvalue directly to a list-initialized wrapper."
clauses = ["class.conv.ctor", "dcl.init.list"]
mode = "run"
result = 42
*/
struct Base {};
struct A : Base {
  static int f(int x) { return x + 1; }
};
struct C {
  int n;
  template<class F> C(F &&fn) : n(fn(41)) {}
};

int main() { return C{A{}.f}.n; }
