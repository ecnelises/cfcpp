/* cf-test
purpose = "Assignment through the prefix result modifies the original object."
clauses = ["over.built", "expr.pre.incr"]
mode = "run"
result = 42
*/
struct C {
  int n = 0;
  operator int &() { return n; }
};
int main() {
  C c;
  ++c = 42;
  return c.n;
}
