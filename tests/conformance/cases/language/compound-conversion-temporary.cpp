/* cf-test
purpose = "Use the reference produced by a temporary proxy with an rvalue-qualified conversion."
clauses = ["over.built", "over.match.oper", "class.conv.fct"]
mode = "run"
result = 42
*/
struct V {
  int *p;
  operator int &() && { return *p; }
};
int main() {
  int v = 40;
  V{ &v} += 2;
  return v;
}
