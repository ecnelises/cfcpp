/* cf-test
purpose = "Prefix increment modifies the referenced int."
clauses = ["over.built", "expr.pre.incr"]
mode = "run"
result = 42
*/
struct C {
  int n = 41;
  operator int &() { return n; }
};
int main() {
  C c;
  auto x = ++c;
  return x == 42 && c.n == 42 ? 42 : 0;
}
