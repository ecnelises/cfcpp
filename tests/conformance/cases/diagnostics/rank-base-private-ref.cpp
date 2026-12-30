/* cf-test
purpose = "Check access when binding the selected base reference."
clauses = ["over.best.ics", "over.ics.ref"]
mode = "diagnose"
code = "E.type.reference"
*/
struct B {
  int n;
  int f() { return 42; }
};
struct D : private B {};
int pick(B &) { return 42; }
int pick(...) { return 2; }
int main() {
  D d{};
  return pick(d); // cf-fail
}
