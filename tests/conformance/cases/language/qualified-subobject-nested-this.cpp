/* cf-test
purpose = "A nested explicit receiver must not inherit the path of the enclosing call."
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
  int answer() { return this->R::apply(this->L::get()); }
};
int main() {
  Pair p;
  p.L::n = 19;
  p.R::n = 23;
  return p.answer();
}
