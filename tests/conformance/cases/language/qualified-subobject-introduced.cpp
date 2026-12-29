/* cf-test
purpose = "Recover the selected path when both branches reintroduce the same function."
clauses = ["expr.ref", "namespace.udecl"]
mode = "run"
result = 42
*/
struct Base {
  int n;
  int get() const { return n; }
};
struct L : Base {
  using Base::get;
};
struct R : Base {
  using Base::get;
};
struct Pair : L, R {
  int answer() { return L::get() + R::get(); }
};
int main() {
  Pair p;
  p.L::n = 19;
  p.R::n = 23;
  return p.answer();
}
