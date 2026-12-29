/* cf-test
purpose = "Adjust the implicit receiver and a nested call in its argument independently."
clauses = ["class.member.lookup"]
mode = "run"
result = 42
*/
struct Base {
  int n;
  int get() const { return n; }
  int apply(int v) const { return v + n; }
};
struct L : Base {};
struct R : Base {};
struct Pair : L, R {
  int answer() { return L::apply(R::get()); }
};
int main() {
  Pair p;
  p.L::n = 19;
  p.R::n = 23;
  return p.answer();
}
