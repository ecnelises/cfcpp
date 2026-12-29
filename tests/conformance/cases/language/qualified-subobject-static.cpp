/* cf-test
purpose = "A qualified static call requires no unique subobject."
clauses = ["expr.ref"]
mode = "run"
result = 42
*/
struct Base {
  int n;
  static int twice(int n) { return n + n; }
};
struct L : Base {};
struct R : Base {};
struct Pair : L, R {
  int answer() { return Base::twice(21); }
};
int main() {
  Pair p;
  p.L::n = 19;
  p.R::n = 23;
  return p.answer();
}
