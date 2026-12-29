/* cf-test
purpose = "Perform a separate derived-to-base argument conversion for each call."
clauses = ["expr.ref"]
mode = "run"
result = 42
*/
struct Base {
  int n;
  int get() const { return n; }
};
struct L : Base {
  int read(L &) { return get(); }
};
struct R : Base {
  int read(R &) { return get(); }
};
struct Pair : L, R {
  int answer() { return L::read(*this) + R::read(*this); }
};
int main() {
  Pair p;
  p.L::n = 19;
  p.R::n = 23;
  return p.answer();
}
