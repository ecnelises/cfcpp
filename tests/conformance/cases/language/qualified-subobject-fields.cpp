/* cf-test
purpose = "Qualified field accesses still distinguish the two subobjects."
clauses = ["class.member.lookup"]
mode = "run"
result = 42
*/
struct Base {
  int n;
};
struct L : Base {};
struct R : Base {};
struct Pair : L, R {
  int answer() { return L::n + R::n; }
};
int main() {
  Pair p;
  p.L::n = 19;
  p.R::n = 23;
  return p.answer();
}
