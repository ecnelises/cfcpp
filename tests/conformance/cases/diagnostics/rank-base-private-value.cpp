/* cf-test
purpose = "Check a selected base conversion for a by-value parameter."
clauses = ["over.best.ics", "class.access.base"]
mode = "diagnose"
code = "E.class.conversion"
*/
struct B {
  int n;
  int f() { return 42; }
};
struct D : private B {};
int pick(B) { return 42; }
int pick(...) { return 2; }
int main() {
  D d{};
  return pick(d); // cf-fail
}
