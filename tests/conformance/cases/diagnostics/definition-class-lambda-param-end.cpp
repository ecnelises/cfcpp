/* cf-test
purpose = "End the scope of an explicit template parameter after the lambda."
clauses = ["expr.prim.lambda.capture"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct A {
  int f() {
    return []<class get>(get g) { return get(42); }(42) + get(0); // cf-fail
  }
};
int main() { return 42; }
