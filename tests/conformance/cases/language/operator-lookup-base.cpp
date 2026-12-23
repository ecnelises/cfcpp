/* cf-test
purpose = "Find an inherited binary operator through class member lookup."
clauses = ["class.member.lookup","over.match.oper"]
mode = "run"
result = 42
*/
struct B {
  int v;
  int operator+(int x) const { return v + x; }
};
struct D : B {};
int main() {
  D d{{40}};
  return d + 2;
}
