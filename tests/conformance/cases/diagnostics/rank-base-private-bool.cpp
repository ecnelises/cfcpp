/* cf-test
purpose = "Do not fall back to a worse bool conversion."
clauses = ["over.best.ics", "conv.bool"]
mode = "diagnose"
code = "E.class.conversion"
*/
struct B {
  int n;
  int f() { return 42; }
};
struct D : private B {};
int pick(B *) { return 42; }
int pick(bool) { return 1; }
int pick(...) { return 8; }
int main() {
  D d{};
  return pick(&d); // cf-fail
}
