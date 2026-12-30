/* cf-test
purpose = "Convert a data member pointer from a base to its derived class."
clauses = ["conv.mem", "over.best.ics"]
mode = "run"
result = 42
*/
struct B {
  int n;
  int f() { return 42; }
};
struct D : B {};
int pick(int D::*) { return 42; }
int pick(...) { return 2; }
int main() {
  D d{};
  return pick(&B::n);
}
