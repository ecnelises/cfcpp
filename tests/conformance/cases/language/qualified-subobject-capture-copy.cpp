/* cf-test
purpose = "Use the captured object copy for qualified calls on both branches."
clauses = ["expr.ref", "expr.prim.lambda"]
mode = "run"
result = 42
*/
struct Base {
  int n;
  int get() const { return n; }
};
struct L : Base {};
struct R : Base {};
struct Pair : L, R {
  int answer() {
    return [*this] { return L::get() + R::get(); }();
  }
};
int main() {
  Pair p;
  p.L::n = 19;
  p.R::n = 23;
  return p.answer();
}
