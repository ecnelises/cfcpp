/* cf-test
purpose = "Preserve binding to an existing source object of the destination type."
clauses = ["over.match.list", "over.ics.list"]
mode = "run"
result = 42
*/
struct X {
  int n;
  X(int v, int w) : n(v * w) {}
  X(const X &x) : n(x.n) {}
};
int main() {
  X x(6, 7);
  X y({x});
  return y.n;
}
