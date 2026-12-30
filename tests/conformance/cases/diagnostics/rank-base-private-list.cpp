/* cf-test
purpose = "Check the selected list initialization before considering any fallback."
clauses = ["over.best.ics", "over.ics.list"]
mode = "diagnose"
code = "E.type.conversion"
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
  return pick({d}); // cf-fail
}
