/* cf-test
purpose = "Use protected members through each branch from within the derived class."
clauses = ["expr.ref"]
mode = "run"
result = 42
*/
struct Base {
  int n;

protected:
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
