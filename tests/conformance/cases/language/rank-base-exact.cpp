/* cf-test
purpose = "An inaccessible base of a non-winning candidate has no effect on a better overload."
clauses = ["over.best.ics", "class.access.base"]
mode = "run"
result = 42
*/
struct B {
  int n;
  int f() { return 42; }
};
struct D : private B {};
int pick(B *) { return 1; }
int pick(D *) { return 42; }
int pick(...) { return 8; }
int main() {
  D d{};
  return pick(&d);
}
