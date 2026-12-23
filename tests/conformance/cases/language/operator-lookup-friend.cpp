/* cf-test
purpose = "An ADL-only friend competes with member operator candidates."
clauses = ["basic.lookup.argdep","over.match.oper"]
mode = "run"
result = 42
*/
struct X {
  int operator*(long) const { return 1; }
  friend int operator*(const X &, int) { return 42; }
};
int main() {
  X x;
  return x * 2;
}
