/* cf-test
purpose = "Preserve suppression of dispatch on both implicit and explicit calls."
clauses = ["expr.ref"]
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
  int answer() { return this->L::get() + R::get(); }
};
int main() {
  Pair p;
  p.L::n = 19;
  p.R::n = 23;
  return p.answer();
}
