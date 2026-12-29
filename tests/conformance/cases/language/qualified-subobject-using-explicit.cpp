/* cf-test
purpose = "Apply receiver adjustment to a public introduction on an explicit object."
clauses = ["expr.ref"]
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
  int answer() { return this->L::get() + this->R::get(); }
};
int main() {
  Pair p;
  p.L::n = 19;
  p.R::n = 23;
  return p.answer();
}
