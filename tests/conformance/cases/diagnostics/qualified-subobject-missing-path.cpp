/* cf-test
purpose = "A repeated inherited function requires an unambiguous receiver."
clauses = ["expr.ref"]
mode = "diagnose"
code = "E.class.conversion"
*/
struct Base {
  int n;
  int get() const { return n; }
};
struct L : Base {};
struct R : Base {};
struct Pair : L, R {
  int answer() { return get() + 19; } // cf-fail
};
int main() {
  Pair p;
  p.L::n = 19;
  p.R::n = 23;
  return p.answer();
}
