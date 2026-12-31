/* cf-test
purpose = "Check the inner call when constructing the current instantiation."
clauses = ["dcl.init", "temp.local"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct A {
  int n;
  A(int m) : n(m) {}
  int f() {
    A x(missing(42)); // cf-fail
    return x.n;
  }
};
int main() { return 42; }
