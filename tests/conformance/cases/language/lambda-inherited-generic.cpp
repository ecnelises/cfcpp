/* cf-test
purpose = "Recover the implicit instance when instantiating a generic closure."
clauses = ["expr.prim.lambda.capture", "class.member.lookup", "temp.inst"]
mode = "run"
result = 42
*/
struct Base {
  int f(int n) { return n; }
};
struct D : Base {
  int run() {
    return [=](auto n) { return f(n); }(42);
  }
};
int main() {
  D d;
  return d.run();
}
