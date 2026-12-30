/* cf-test
purpose = "Ignore virtual inheritance on a losing member pointer conversion."
clauses = ["conv.mem", "class.mi"]
mode = "run"
result = 42
*/
struct B {
  int n;
  int f() { return 42; }
};
struct D : virtual B {};
int pick(int D::*) { return 1; }
int pick(int B::*) { return 42; }
int pick(...) { return 8; }
int main() {
  D d{};
  return pick(&B::n);
}
