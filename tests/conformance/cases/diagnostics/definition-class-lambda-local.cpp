/* cf-test
purpose = "Check a fixed local within a closure."
clauses = ["expr.prim.lambda.capture"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct S {
  int f(T x) {
    return [] {
      int v = 4;
      return missing(v); // cf-fail
    }();
  }
};
int main() { return 42; }
