/* cf-test
purpose = "Keep the exact match in the presence of a private derived overload."
clauses = ["conv.mem", "over.best.ics"]
mode = "run"
result = 42
*/
struct B {
  int n;
  int f() { return 42; }
};
struct D : private B {};
int pick(int D::*) { return 1; }
int pick(int B::*) { return 42; }
int pick(...) { return 8; }
int main() {
  D d{};
  return pick(&B::n);
}
