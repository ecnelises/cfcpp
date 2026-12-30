/* cf-test
purpose = "Use the fallback when no base relationship exists."
clauses = ["over.best.ics", "conv.ptr"]
mode = "run"
result = 42
*/
struct B {
  int n;
  int f() { return 42; }
};
struct D {};
int pick(B *) { return 42; }
int pick(...) { return 2; }
int main() {
  D d{};
  return pick(&d) + 40;
}
