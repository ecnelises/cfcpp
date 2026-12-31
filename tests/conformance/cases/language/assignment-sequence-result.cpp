/* cf-test
purpose = "Keep the ABI slots for a hidden result and for the implicit object."
clauses = ["intro.execution", "expr.ass", "expr.call", "over.match.oper"]
mode = "run"
result = 42
[cxx26]
clauses = ["intro.execution", "expr.assign", "expr.call", "over.match.oper"]
*/
int calls = 0;
struct Big {
  int a[12];
};
struct V {
  int n;
  Big operator-=(int k) { return {n - k}; }
} v{44};
V &lhs() {
  calls = calls * 10 + 1;
  return v;
}
int rhs() {
  calls = calls * 10 + 2;
  return 2;
}

int main() {
  Big b = lhs() -= rhs();
  return calls == 21 ? b.a[0] : calls;
}
