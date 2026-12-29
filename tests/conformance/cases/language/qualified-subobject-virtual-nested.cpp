/* cf-test
purpose = "Suppress dispatch on the qualified call used as an argument."
clauses = ["expr.ref", "class.virtual"]
mode = "run"
result = 42
*/
struct Base {
  int n;
  virtual int get() const { return n; }
  virtual int apply(int v) const { return v + n; }
};
struct L : Base {};
struct R : Base {};
struct Pair : L, R {
  int get() const override { return 0; }
  int answer() { return L::apply(R::get()); }
};
int main() {
  Pair p;
  p.L::n = 19;
  p.R::n = 23;
  return p.answer();
}
