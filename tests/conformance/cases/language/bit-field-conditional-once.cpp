/* cf-test
purpose = "A conditional glvalue evaluates its selector once on a read-modify-write."
clauses = ["class.bit","expr.cond"]
mode = "run"
result = 42
*/
struct X {
  unsigned a : 4, b : 6;
};
int main() {
  X x{1, 38};
  int n = 0;
  (n++ ? x.a : x.b) += 2;
  return n + x.a + x.b;
}
