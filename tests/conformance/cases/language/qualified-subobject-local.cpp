/* cf-test
purpose = "Use distinct paths in a local derived class."
clauses = ["class.member.lookup"]
mode = "run"
result = 42
*/
int main() {
  struct Base {
    int n;
    int get() const { return n; }
  };
  struct L : Base {};
  struct R : Base {};
  struct Pair : L, R {
    int answer() { return L::get() + R::get(); }
  };
  Pair p;
  p.L::n = 19;
  p.R::n = 23;
  return p.answer();
}
