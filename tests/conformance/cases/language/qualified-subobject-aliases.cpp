/* cf-test
purpose = "Local type aliases specify different subobject paths."
clauses = ["class.member.lookup"]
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
    using A = L;
    using B = R;
    return A::get() + B::get();
  }
};
int main() {
  Pair p;
  p.L::n = 19;
  p.R::n = 23;
  return p.answer();
}
