/* cf-test
purpose = "A namespace-scope definition keeps the access granted to an earlier friend declaration."
clauses = ["class.friend"]
mode = "run"
result = 42
*/
class X {
  int n = 42;
  friend int read(X &);
};
int read(X &x) { return x.n; }
int main() {
  X x;
  return read(x);
}
