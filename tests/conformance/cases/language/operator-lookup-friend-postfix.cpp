/* cf-test
purpose = "Compare implicit and declared object bindings for a postfix operator."
clauses = ["over.match.oper","over.ics.rank"]
mode = "run"
result = 42
*/
struct X {
  int n;
  int operator++(int) const { return 1; }
  friend int operator++(X &x, int) { return x.n++; }
};
int main() {
  X x{42};
  return x++;
}
