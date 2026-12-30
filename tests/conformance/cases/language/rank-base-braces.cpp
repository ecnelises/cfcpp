/* cf-test
purpose = "Preserve a viable braced base conversion."
clauses = ["over.best.ics", "over.ics.list"]
mode = "run"
result = 42
*/
struct B {
  int n;
  int f() { return 42; }
};
struct D : B {};
int pick(B) { return 42; }
int pick(...) { return 2; }
int main() {
  D d{};
  return pick({d});
}
