/* cf-test
purpose = "Check protected inheritance at the conversion site."
clauses = ["over.best.ics", "class.access.base"]
mode = "diagnose"
code = "E.class.conversion"
*/
struct B {
  int n;
  int f() { return 42; }
};
struct D : protected B {};
int pick(B *) { return 42; }
int pick(...) { return 2; }
int main() {
  D d{};
  return pick(&d); // cf-fail
}
