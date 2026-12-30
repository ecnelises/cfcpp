/* cf-test
purpose = "Ignore an ambiguous subobject path on a losing conversion."
clauses = ["conv.mem", "class.mi"]
mode = "run"
result = 42
*/
struct B {
  int n;
  int f() { return 42; }
};
struct L : B {};
struct R : B {};
struct D : L, R {};
int pick(int D::*) { return 1; }
int pick(int B::*) { return 42; }
int pick(...) { return 8; }
int main() {
  D d{};
  return pick(&B::n);
}
