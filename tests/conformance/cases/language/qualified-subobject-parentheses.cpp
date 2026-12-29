/* cf-test
purpose = "Preserve the qualified receiver when the called member name is parenthesized."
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
  int answer() { return (L::get)() + (R::get)(); }
};
int main() {
  Pair p;
  p.L::n = 19;
  p.R::n = 23;
  return p.answer();
}
