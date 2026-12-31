/* cf-test
purpose = "Clean up a completed by-value parameter if evaluating the receiver throws."
clauses = ["intro.execution", "expr.ass", "expr.call", "over.match.oper"]
mode = "run"
result = 42
[cxx26]
clauses = ["intro.execution", "expr.assign", "expr.call", "over.match.oper"]
*/
int live = 0;
struct Arg {
  int k;
  Arg(int k) : k(k) { ++live; }
  Arg(const Arg &x) : k(x.k) { ++live; }
  ~Arg() { --live; }
};
struct V {
  int n = 40;
  int operator+=(Arg rhs) { return n += rhs.k; }
} v;
V &lhs() {
  if (live > 0)
    throw 1;
  return v;
}

int main() {
  try {
    lhs() += Arg(2);
  } catch (int) {
    return live == 0 && v.n == 40 ? 42 : 1;
  }
  return 2;
}
