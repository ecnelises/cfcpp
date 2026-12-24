/* cf-test
purpose = "A captured derived object adjusts the implicit receiver to its second base."
clauses = ["expr.prim.lambda.capture", "class.member.lookup", "class.derived"]
mode = "run"
result = 42
*/
struct L {
  int u = 1;
};
struct R {
  int x = 41;
  int f() { return x; }
};
struct D : L, R {
  int run() {
    return [=] { return u + f(); }();
  }
};
int main() {
  D d;
  return d.run();
}
