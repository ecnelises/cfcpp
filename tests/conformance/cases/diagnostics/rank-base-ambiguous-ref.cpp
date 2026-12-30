/* cf-test
purpose = "Check a selected reference to distinct base subobjects."
clauses = ["over.best.ics", "over.ics.ref"]
mode = "diagnose"
code = "E.type.reference"
*/
struct B {
  int n;
  int f() { return 42; }
};
struct L : B {};
struct R : B {};
struct D : L, R {};
int pick(B &) { return 42; }
int pick(...) { return 2; }
int main() {
  D d{};
  return pick(d); // cf-fail
}
