/* cf-test
purpose = "A const view of a pointer leaves its pointee writable."
clauses = ["expr.prim.id.unqual", "basic.contract.eval"]
mode = "run"
result = 42
years = [26]
*/
struct Counter {
  mutable int n = 0;
};
int next(int *p, Counter &c) pre(++*p > 0) pre(++c.n > 0) { return *p + c.n; }
int main() {
  int n = 40;
  Counter c;
  return next(&n, c);
}
