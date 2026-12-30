/* cf-test
purpose = "Reject binding through an inaccessible protected base."
clauses = ["over.best.ics", "over.ics.ref"]
mode = "diagnose"
code = "E.type.reference"
*/
struct B {
  int n;
  int f() { return 42; }
};
struct D : protected B {};
int pick(B &) { return 42; }
int pick(...) { return 2; }
int main() {
  D d{};
  return pick(d); // cf-fail
}
