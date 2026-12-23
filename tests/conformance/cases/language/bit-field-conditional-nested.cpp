/* cf-test
purpose = "Nested selections preserve the chosen field through a prefix increment."
clauses = ["class.bit","expr.cond"]
mode = "run"
result = 42
*/
struct X {
  unsigned a : 3, b : 6, c : 4;
};
int main() {
  X x{1, 39, 1};
  bool c = true;
  bool f = false;
  ++(c ? (f ? x.a : x.b) : x.c);
  return x.a + x.b + x.c;
}
