/* cf-test
purpose = "Reject a selected pointer conversion to a const private base."
clauses = ["over.best.ics", "conv.qual"]
mode = "diagnose"
code = "E.class.conversion"
*/
struct B {
  int n;
  int f() { return 42; }
};
struct D : private B {};
int pick(B const *) { return 42; }
int pick(...) { return 2; }
int main() {
  D d{};
  return pick(&d); // cf-fail
}
