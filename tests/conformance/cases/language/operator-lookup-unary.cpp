/* cf-test
purpose = "Find a unary minus declared in a base class."
clauses = ["over.unary","class.member.lookup"]
mode = "run"
result = 42
*/
struct B {
  int v;
  int operator-() const { return -v; }
};
struct D : B {};
int main() {
  D d{{-42}};
  return -d;
}
