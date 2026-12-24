/* cf-test
purpose = "Allow a const member call on a reference parameter."
clauses = ["expr.prim.id.unqual", "expr.call"]
mode = "run"
result = 42
years = [26]
*/
struct M {
  int n;
  int check() const { return n; }
};
int f(M &a) pre(a.check() > 0) post(r : r == a.n) { return a.n; }
int main() {
  M a{42};
  return f(a);
}
