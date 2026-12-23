/* cf-test
purpose = "Stop lookup when an operator declared in the derived class hides the base."
clauses = ["class.member.lookup","over.match.oper"]
mode = "run"
result = 42
*/
struct B {
  int operator+(int) const { return 1; }
};
struct D : B {
  int operator+(long) const { return 42; }
};
int main() {
  D d;
  return d + 2;
}
