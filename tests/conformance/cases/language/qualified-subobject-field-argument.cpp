/* cf-test
purpose = "Read a field on the right branch while calling a member on the left."
clauses = ["class.member.lookup"]
mode = "run"
result = 42
*/
struct Base {
  int n;
  int apply(int v) const { return v + n; }
};
struct L : Base {};
struct R : Base {};
struct Pair : L, R {
  int answer() { return L::apply(R::n); }
};
int main() {
  Pair p;
  p.L::n = 19;
  p.R::n = 23;
  return p.answer();
}
