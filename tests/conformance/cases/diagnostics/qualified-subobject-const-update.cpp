/* cf-test
purpose = "Reject updates to either subobject of a const implicit object."
clauses = ["class.member.lookup"]
mode = "diagnose"
code = "E.overload.none"
*/
struct Base {
  int n;
  int get() const { return n; }
  int adjust(int v) {
    n += v;
    return n;
  }
};
struct L : Base {};
struct R : Base {};
struct Pair : L, R {
  int answer() const {
    L::adjust(2); // cf-fail
    R::adjust(-2);
    return L::get() + R::get();
  }
};
int main() {
  Pair p;
  p.L::n = 19;
  p.R::n = 23;
  return p.answer();
}
