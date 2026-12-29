/* cf-test
purpose = "Qualification still finds a method redeclared in an intermediate class."
clauses = ["expr.ref"]
mode = "run"
result = 42
*/
struct Base {
  int n;
  int get() const { return n; }
};
struct L : Base {
  int get() const { return Base::get(); }
};
struct R : Base {
  int get() const { return Base::get(); }
};
struct Pair : L, R {
  int answer() { return L::get() + R::get(); }
};
int main() {
  Pair p;
  p.L::n = 19;
  p.R::n = 23;
  return p.answer();
}
