/* cf-test
purpose = "Reject a selected private base pointer conversion despite an ellipsis."
clauses = ["over.best.ics", "class.access.base"]
mode = "diagnose"
code = "E.class.conversion"
*/
struct B {
  int n;
  int f() { return 42; }
};
struct D : private B {};
int pick(B *) { return 42; }
int pick(...) { return 2; }
int main() {
  D d{};
  return pick(&d); // cf-fail
}
