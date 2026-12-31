/* cf-test
purpose = "A qualified member template call after a member class template-id remains an expression."
clauses = ["temp.names", "expr.prim.id.qual"]
mode = "run"
result = 42
*/
template<class T = int> int f() { return 42; }
struct S {
  template<class T = int> static int f() { return 42; }
  static int call() { return 42; }
  template<class T> static constexpr int v = 42;
  static constexpr int val = 42;
  template<class> struct A {
    template<class> static int f() { return 42; }
  };
};
int main() { return S::template A<int>::template f<int>(); }
