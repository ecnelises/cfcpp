/* cf-test
purpose = "A virtual and a non-virtual occurrence of the same type remain distinct."
clauses = ["class.mi"]
mode = "run"
result = 42
*/
struct V {
  int n = 1;
};
struct L : virtual V {};
struct R : V {};
struct D : L, R {};
int main() {
  D d;
  L &l = d;
  R &r = d;
  l.n = 41;
  return l.n + r.n;
}
