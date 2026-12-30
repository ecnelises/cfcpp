/* cf-test
purpose = "Prefix decrement keeps the narrow referenced type."
clauses = ["over.built", "expr.pre.incr"]
mode = "run"
result = 42
*/
struct C {
  short n = 41;
  operator short &() { return n; }
};
int main() {
  C c;
  auto x = --c;
  return x == 40 && c.n == 40 ? 42 : 0;
}
