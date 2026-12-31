/* cf-test
purpose = "Sequence a non-member operator right to left without swapping its parameters."
clauses = ["intro.execution", "expr.ass", "expr.call", "over.match.oper"]
mode = "run"
result = 42
[cxx26]
clauses = ["intro.execution", "expr.assign", "expr.call", "over.match.oper"]
*/
int calls = 0;
struct V {
  int x = 40;
} v;
int operator+=(V &v, int other) { return v.x += other; }
V &lhs() {
  calls = calls * 10 + 1;
  return v;
}
int rhs() {
  calls = calls * 10 + 2;
  return 2;
}
int main() {
  int n = lhs() += rhs();
  return calls == 21 ? n : calls;
}
