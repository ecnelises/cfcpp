/* cf-test
purpose = "Reject a selected conversion to two distinct base subobjects."
clauses = ["over.best.ics", "class.mi"]
mode = "diagnose"
code = "E.class.conversion"
*/
struct B {
  int n;
  int f() { return 42; }
};
struct L : B {};
struct R : B {};
struct D : L, R {};
int pick(B *) { return 42; }
int pick(...) { return 2; }
int main() {
  D d{};
  return pick(&d); // cf-fail
}
