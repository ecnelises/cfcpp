/* cf-test
purpose = "Rewrite inequality in terms of inherited equality."
clauses = ["over.match.oper","class.member.lookup"]
mode = "run"
result = 42
*/
struct B {
  int n;
  bool operator==(const B &b) const { return n == b.n; }
};
struct D : B {};
int main() {
  D a{{1}}, b{{2}};
  return a != b && a == a ? 42 : 1;
}
