/* cf-test
purpose = "Naming the repeated base itself cannot select one subobject."
clauses = ["class.member.lookup"]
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
  int answer() { return Base::get(); } // cf-fail
};
int main() {
  Pair p;
  p.L::n = 19;
  p.R::n = 23;
  return p.answer();
}
