/* cf-test
purpose = "Prefer the shared base to void pointer conversion."
clauses = ["over.best.ics", "conv.ptr"]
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
int pick(B *) { return 42; }
int pick(void *) { return 1; }
int pick(...) { return 8; }
int main() {
  D d{};
  return pick(&d);
}
