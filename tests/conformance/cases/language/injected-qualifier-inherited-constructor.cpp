/* cf-test
purpose = "Keep a constructor using-declaration valid."
clauses = ["class.qual"]
mode = "run"
result = 42
*/
struct B {
  int i;
  B(int n) : i(n) {}
};
struct D : B {
  using B::B;
};
int main() { return D{42}.i; }
