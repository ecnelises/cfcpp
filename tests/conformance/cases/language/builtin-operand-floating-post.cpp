/* cf-test
purpose = "Postfix decrement updates the referenced double."
clauses = ["over.built", "expr.post.incr"]
mode = "run"
result = 42
*/
struct C {
  double n = 41;
  operator double &() { return n; }
};
int main() {
  C c;
  auto x = c--;
  return x == 41 && c.n == 40 ? 42 : 0;
}
