/* cf-test
purpose = "Recognize an injected class name in a local static declaration."
clauses = ["dcl.init", "temp.local"]
mode = "run"
result = 42
*/
template<class T> struct A {
  int n;
  A(int m) : n(m) {}
  int f() {
    static const A x(42);
    return x.n;
  }
};
int main() { return A<int>(42).f(); }
