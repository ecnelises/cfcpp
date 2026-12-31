/* cf-test
purpose = "Check an integer init-capture."
clauses = ["expr.prim.lambda.capture"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct S {
  int f(T x) {
    return [n = 42] { return missing(n); }(); // cf-fail
  }
};
int main() { return 42; }
