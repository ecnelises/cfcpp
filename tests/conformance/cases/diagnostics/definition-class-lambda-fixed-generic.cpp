/* cf-test
purpose = "Check a fixed argument in a generic lambda."
clauses = ["expr.prim.lambda.capture"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct A {
  int f() {
    return []<class U>(U g) { return missing(42); }(42); // cf-fail
  }
};
int main() { return 42; }
