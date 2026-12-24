/* cf-test
purpose = "An inherited instance method cannot be called without capturing the enclosing object."
clauses = ["expr.prim.lambda.capture", "class.member.lookup"]
mode = "diagnose"
code = "E.overload.none"
*/
struct B {
  int f() { return 42; }
};
struct D : B {
  int run() {
    return [] {
      return f(); // cf-fail
    }();
  }
};
int main() {
  D d;
  return d.run();
}
