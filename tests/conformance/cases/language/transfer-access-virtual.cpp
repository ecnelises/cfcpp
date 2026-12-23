/* cf-test
purpose = "Copy the shared virtual base exactly once through a protected constructor."
clauses = ["class.copy.ctor","class.protected","class.mi"]
mode = "run"
result = 42
*/
struct A {
  int n = 40;

protected:
  A() = default;
  A(const A &a) : n(a.n + 2) {}
};
struct L : virtual A {};
struct R : virtual A {};
struct D : L, R {};
int main() {
  D a;
  D b = a;
  return b.n;
}
