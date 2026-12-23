/* cf-test
purpose = "A public using-declaration exposes a protected operator."
clauses = ["namespace.udecl","class.access.base"]
mode = "run"
result = 42
*/
struct B {
protected:
  int operator+(int) const { return 42; }
};
struct D : B {
  using B::operator+;
};
int main() {
  D d;
  return d + 2;
}
