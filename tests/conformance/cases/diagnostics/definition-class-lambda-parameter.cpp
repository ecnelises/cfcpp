/* cf-test
purpose = "Check an explicitly typed scalar parameter."
clauses = ["expr.prim.lambda.capture"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct S {
  int f(T x) {
    return [](int v) { return missing(v); }(42); // cf-fail
  }
};
int main() { return 42; }
