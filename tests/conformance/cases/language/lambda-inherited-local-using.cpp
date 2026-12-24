/* cf-test
purpose = "A block using-declaration hides the inherited overload in a capturing lambda."
clauses = ["expr.prim.lambda.capture", "class.member.lookup", "namespace.udecl"]
mode = "run"
result = 42
*/
namespace ops {
int f(int i) { return i + 2; }
} // namespace ops
struct Base {
  int f(int x) { return 0; }
};
struct D : Base {
  int run() {
    using ops::f;
    return [this] { return f(40); }();
  }
};
int main() {
  D d;
  return d.run();
}
