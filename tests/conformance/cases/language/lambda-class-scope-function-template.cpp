/* cf-test
purpose = "Pass a member initializer closure to a function template."
clauses = ["expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
template<class F> int call(F f) { return f(); }
struct X {
  int n = 42;
  int result = call([&] { return n; });
};
int main() {
  X x;
  return x.result;
}
