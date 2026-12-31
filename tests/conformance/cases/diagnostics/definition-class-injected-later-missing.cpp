/* cf-test
purpose = "Continue fixed lookup after an injected-name declaration."
clauses = ["dcl.init", "temp.local"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct A {
  int n;
  A(int m) : n(m) {}
  int f() {
    static const A x(42);
    return missing(42); // cf-fail
  }
};
int main() { return 42; }
