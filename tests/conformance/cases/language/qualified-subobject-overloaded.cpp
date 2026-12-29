/* cf-test
purpose = "Keep the base overload alongside another declaration in the naming class."
clauses = ["expr.ref"]
mode = "run"
result = 42
*/
struct Base {
  int n;
  int get() const { return n; }
};
struct L : Base {};
struct R : Base {
  using Base::get;
  int get(int) { return 1; }
};
struct Pair : L, R {
  int answer() { return R::get() + L::get(); }
};
int main() {
  Pair p;
  p.L::n = 19;
  p.R::n = 23;
  return p.answer();
}
