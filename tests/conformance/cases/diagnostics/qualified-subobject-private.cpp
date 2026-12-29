/* cf-test
purpose = "Reject access through a private inheritance path without a public introduction."
clauses = ["expr.ref"]
mode = "diagnose"
code = "E.class.conversion"
*/
struct Base {
  int n;
  int get() const { return n; }
};
struct L : Base {};
struct R : private Base {
public:
  using Base::n;
};
struct Pair : L, R {
  int answer() { return L::get() + R::get(); } // cf-fail
};
int main() {
  Pair p;
  p.L::n = 19;
  p.R::n = 23;
  return p.answer();
}
