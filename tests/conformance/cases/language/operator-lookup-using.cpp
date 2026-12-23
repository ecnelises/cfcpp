/* cf-test
purpose = "Combine a base operator brought in by using with a local overload."
clauses = ["namespace.udecl","over.match.oper"]
mode = "run"
result = 42
*/
struct B {
  int operator+(int) const { return 42; }
};
struct D : B {
  using B::operator+;
  int operator+(long) const { return 1; }
};
int main() {
  D d;
  return d + 2;
}
