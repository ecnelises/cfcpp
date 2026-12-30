/* cf-test
purpose = "Choose the fallback for member pointers in unrelated classes."
clauses = ["conv.mem", "over.best.ics"]
mode = "run"
result = 42
*/
struct B {
  int n;
  int f() { return 42; }
};
struct D {};
int pick(int D::*) { return 42; }
int pick(...) { return 2; }
int main() {
  D d{};
  return pick(&B::n) + 40;
}
