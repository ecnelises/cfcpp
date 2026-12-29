/* cf-test
purpose = "Distinguish a virtual base from a repeated non-virtual base reached by another path."
clauses = ["expr.ref", "class.mi"]
mode = "run"
result = 42
*/
struct Base {
  int n;
  int get() const { return n; }
};
struct L : virtual Base {
  using Base::get;
};
struct R : Base {
  using Base::get;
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
