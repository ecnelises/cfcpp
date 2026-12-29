/* cf-test
purpose = "A qualifier must denote a class of the receiver hierarchy."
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
  int answer() {
    struct Other {
      int get();
    };
    return Other::get(); // cf-fail
  }
};
int main() {
  Pair p;
  p.L::n = 19;
  p.R::n = 23;
  return p.answer();
}
