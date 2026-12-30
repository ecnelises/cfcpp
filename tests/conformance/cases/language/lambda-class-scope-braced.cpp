/* cf-test
purpose = "Capture the object in a braced member initializer."
clauses = ["expr.prim.lambda.capture", "dcl.init.list"]
mode = "run"
result = 42
*/
struct X {
  int n = 42;
  int result{[&] { return n; }()};
};
int main() {
  X x;
  return x.result;
}
