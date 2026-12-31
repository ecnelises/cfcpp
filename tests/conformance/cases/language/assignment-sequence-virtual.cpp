/* cf-test
purpose = "Dispatch the virtual operator on the receiver after its argument."
clauses = ["intro.execution", "expr.ass", "expr.call", "over.match.oper"]
mode = "run"
result = 42
[cxx26]
clauses = ["intro.execution", "expr.assign", "expr.call", "over.match.oper"]
*/
int calls = 0;
struct Base {
  virtual int operator+=(int x) { return 0; }
};
struct A {
  int a = 0;
};
struct D : A, Base {
  int operator+=(int n) override { return 40 + n; }
} d;
Base &lhs() {
  calls = calls * 10 + 1;
  return d;
}
int rhs() {
  calls = calls * 10 + 2;
  return 2;
}

int main() {
  int x = lhs() += rhs();
  return calls == 21 ? x : 0;
}
