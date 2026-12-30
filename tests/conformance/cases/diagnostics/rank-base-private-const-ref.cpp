/* cf-test
purpose = "Diagnose a selected const reference to an inaccessible base."
clauses = ["over.best.ics", "over.ics.ref"]
mode = "diagnose"
code = "E.type.reference"
*/
struct B {
  int n;
  int f() { return 42; }
};
struct D : private B {};
int pick(B const &) { return 42; }
int pick(...) { return 2; }
int main() {
  D d{};
  return pick(d); // cf-fail
}
