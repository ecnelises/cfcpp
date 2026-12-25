/* cf-test
purpose = "Sequence the object before the source only for explicit member call syntax"
clauses = ["class.copy.assign", "expr.call", "expr.ass"]
mode = "run"
result = 42
[cxx26]
clauses = ["class.copy.assign", "expr.call", "expr.assign"]
*/
struct X { int x; };
X a{0}, b{9};
int log = 0;
X &left() { log = log * 10 + 1; return a; }
X &right() { log = log * 10 + 2; return b; }
int main() {
  left().operator=(right());
  if (log != 12 || a.x != 9) return 0;
  log = 0;
  left() = right();
  return log == 21 ? 42 : 1;
}
