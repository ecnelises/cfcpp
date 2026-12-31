/* cf-test
purpose = "Suppress early lookup for the dependent generic parameter."
clauses = ["expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
template<class T> struct S {
  int f(T x) {
    return [](auto v) { return missing(v); }(x);
  }
};
int main() { return 42; }
