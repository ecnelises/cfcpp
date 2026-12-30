/* cf-test
purpose = "Use the accessible route to a shared base reference."
clauses = ["over.best.ics", "class.access.base"]
mode = "run"
result = 42
*/
struct B {
  int n;
  int f() { return 42; }
};
struct L : virtual B {};
struct R : private virtual B {};
struct D : R, L {};
int pick(B &) { return 42; }
int pick(...) { return 2; }
int main() {
  D d{};
  return pick(d);
}
