/* cf-test
purpose = "An elaborated friend declaration introduces a class with access to private data."
clauses = ["class.friend"]
mode = "run"
result = 42
*/
class X {
  int n = 42;
  friend struct Probe;
};
struct Probe {
  int f(X &x) { return x.n; }
};
int main() {
  X x;
  Probe p;
  return p.f(x);
}
