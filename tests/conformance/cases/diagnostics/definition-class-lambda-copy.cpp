/* cf-test
purpose = "Check a copied scalar at definition time."
clauses = ["expr.prim.lambda.capture", "temp.res"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct S {
  int f(T x) {
    int n = x;
    return [n] { return missing(n); }(); // cf-fail
  }
};
int main() { return 42; }
