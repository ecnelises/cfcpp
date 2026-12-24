/* cf-test
purpose = "Nested capture defaults retain the enclosing receiver through both closures."
clauses = ["expr.prim.lambda.capture", "class.member.lookup"]
mode = "run"
result = 42
*/
struct B {
  int f() { return 42; }
};
struct D : B {
  int run() {
    return [&] { return [&] { return f(); }(); }();
  }
};
int main() {
  D d;
  return d.run();
}
