/* cf-test
purpose = "Select an inherited member pointer and supply the subobject at invocation."
clauses = ["expr.ref", "expr.mptr.oper"]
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
  int answer() {
    int (Base::*f)() const = &L::get;
    return (static_cast<L &>(*this).*f)() + R::n;
  }
};
int main() {
  Pair p;
  p.L::n = 19;
  p.R::n = 23;
  return p.answer();
}
