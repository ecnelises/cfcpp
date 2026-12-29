/* cf-test
purpose = "Apply independent updates on both sides of the diamond."
clauses = ["class.member.lookup"]
mode = "run"
result = 42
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
  int answer() {
    L::adjust(2);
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
