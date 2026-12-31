/* cf-test
purpose = "Check fixed arguments even if this is captured."
clauses = ["expr.prim.lambda.capture"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct S {
  int f(T x) {
    return [this] { return missing(42); }(); // cf-fail
  }
};
int main() { return 42; }
