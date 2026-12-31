/* cf-test
purpose = "Use a generic lambda parameter as the local type."
clauses = ["dcl.init", "expr.prim.lambda"]
mode = "run"
result = 42
*/
template<class T> struct A {
  int f() {
    return []<class U>(U) {
      U x(42);
      return x;
    }(0);
  }
};
int main() { return A<void>{}.f(); }
