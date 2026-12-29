/* cf-test
purpose = "Restore an explicitly introduced member in a local diamond."
clauses = ["expr.ref"]
mode = "run"
result = 42
*/
int main() {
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
  Pair p;
  p.L::n = 19;
  p.R::n = 23;
  return p.answer();
}
