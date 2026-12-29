/* cf-test
purpose = "Follow public using-declarations across a private intermediate base."
clauses = ["expr.ref", "class.access.base"]
mode = "run"
result = 42
*/
struct Base {
  int n;
  int get() const { return n; }
};
struct L : Base {};
struct R : private Base {
public:
  using Base::get;
  using Base::n;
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
