/* cf-test
purpose = "Keep receiver-first order for explicit calls to a compound operator."
clauses = ["intro.execution", "expr.ass", "expr.call", "over.match.oper"]
mode = "run"
result = 42
[cxx26]
clauses = ["intro.execution", "expr.assign", "expr.call", "over.match.oper"]
*/
int calls = 0;
struct V {
  int x = 40;
  int operator+=(int other) { return x += other; }
} v;
V &lhs() {
  calls = calls * 10 + 1;
  return v;
}
int rhs() {
  calls = calls * 10 + 2;
  return 2;
}
int main() {
  int n = lhs().operator+=(rhs());
  return calls == 12 ? n : calls;
}
