/* cf-test
purpose = "A captureless lambda is a structural type and may serve as a template argument"
clauses = ["temp.param","temp.arg.nontype","expr.prim.lambda.closure"]
mode = "run"
result = 42
*/
template <auto f> int g(int x) { return f(x); }
int main() {
  return g<[](int x) { return x + 2; }>(40);
}
