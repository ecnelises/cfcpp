/* cf-test
purpose = "Use different subobjects for calls qualified by the left and right base."
clauses = ["class.member.lookup"]
mode = "run"
result = 42
*/
struct Base {
  int n;
  int get() const { return n; }
};
struct L : Base {};
struct R : Base {};
struct Pair : L, R {
  int answer() { return L::get() + R::get(); }
};
int main() {
  Pair p;
  p.L::n = 19;
  p.R::n = 23;
  return p.answer();
}
