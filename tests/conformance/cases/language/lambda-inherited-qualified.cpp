/* cf-test
purpose = "A base qualifier on a method and field preserves implicit capture of this."
clauses = ["expr.prim.lambda.capture", "class.member.lookup"]
mode = "run"
result = 42
*/
struct B {
  int n = 21;
  int f() { return n; }
};
struct D : B {
  int run() {
    return [&] { return B::n + B::f(); }();
  }
};
int main() {
  D d;
  return d.run();
}
