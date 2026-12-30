/* cf-test
purpose = "Postfix increment returns the prior value."
clauses = ["over.built", "expr.post.incr"]
mode = "run"
result = 42
*/
struct C {
  int n = 41;
  operator int &() { return n; }
};
int main() {
  C c;
  auto x = c++;
  return x == 41 && c.n == 42 ? 42 : 0;
}
