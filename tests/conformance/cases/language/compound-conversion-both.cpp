/* cf-test
purpose = "Use independent ref-qualified conversions on both operands of multiplication assignment."
clauses = ["over.built", "over.match.oper", "class.conv.fct"]
mode = "run"
result = 42
*/
struct L {
  int x = 21;
  operator int &() & { return x; }
};
struct R {
  operator int() && { return 2; }
};
int main() {
  L x;
  int &r = (x *= R{});
  return &r == &x.x ? x.x : 0;
}
