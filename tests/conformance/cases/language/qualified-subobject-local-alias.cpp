/* cf-test
purpose = "Use a qualifier alias in the argument to a different base call."
clauses = ["expr.ref"]
mode = "run"
result = 42
*/
struct Base {
  int n;
  int get() const { return n; }
  int apply(int v) const { return v + n; }
};
struct L : Base {};
struct R : Base {};
struct Pair : L, R {
  int answer() {
    using View = R;
    return L::apply(View::get());
  }
};
int main() {
  Pair p;
  p.L::n = 19;
  p.R::n = 23;
  return p.answer();
}
