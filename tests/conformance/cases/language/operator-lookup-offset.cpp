/* cf-test
purpose = "Adjust the object to the second nonempty base before invoking the operator."
clauses = ["class.member.lookup","over.match.oper"]
mode = "run"
result = 42
*/
struct A {
  int n;
};
struct B {
  int v;
  int operator-(int x) const { return v - x; }
};
struct D : A, B {};
int main() {
  D d{{1}, {44}};
  return d - 2;
}
