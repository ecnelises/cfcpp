/* cf-test
purpose = "Deduce member template arguments through the selected base."
clauses = ["expr.ref"]
mode = "run"
result = 42
*/
struct Base {
  int n;
  template<class T> int fetch(T v) const { return n + v; }
};
struct L : Base {};
struct R : Base {};
struct Pair : L, R {
  int answer() { return L::fetch(0) + R::fetch(0); }
};
int main() {
  Pair p;
  p.L::n = 19;
  p.R::n = 23;
  return p.answer();
}
