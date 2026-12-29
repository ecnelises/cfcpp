/* cf-test
purpose = "Preserve earlier updates through two successive right-base calls."
clauses = ["class.member.lookup"]
mode = "run"
result = 42
*/
struct Base {
  int n;
  int adjust(int v) {
    n += v;
    return n;
  }
};
struct L : Base {};
struct R : Base {};
struct Pair : L, R {
  int answer() {
    int a = R::adjust(1);
    return a + R::adjust(-6);
  }
};
int main() {
  Pair p;
  p.L::n = 19;
  p.R::n = 23;
  return p.answer();
}
