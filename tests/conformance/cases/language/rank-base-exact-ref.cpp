/* cf-test
purpose = "Prefer the exact reference over an ambiguous base conversion."
clauses = ["over.best.ics", "over.ics.ref"]
mode = "run"
result = 42
*/
struct B {
  int n;
  int f() { return 42; }
};
struct L : B {};
struct R : B {};
struct D : L, R {};
int pick(B &) { return 1; }
int pick(D &) { return 42; }
int pick(...) { return 8; }
int main() {
  D d{};
  return pick(d);
}
