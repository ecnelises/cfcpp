/* cf-test
purpose = "Qualification suppresses the final override and selects each base implementation."
clauses = ["expr.ref", "class.virtual"]
mode = "run"
result = 42
*/
struct Base {
  int n;
  virtual int get() const { return n; }
};
struct L : Base {};
struct R : Base {};
struct Pair : L, R {
  int get() const override { return 0; }
  int answer() { return L::get() + R::get(); }
};
int main() {
  Pair p;
  p.L::n = 19;
  p.R::n = 23;
  return p.answer();
}
