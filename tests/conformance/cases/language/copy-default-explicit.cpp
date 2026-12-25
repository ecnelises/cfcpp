/* cf-test
purpose = "Implicit copy-initialization excludes an explicit mutable copy even if its trailing parameter has a default."
clauses = ["class.copy.ctor", "over.match.ctor"]
mode = "run"
result = 42
*/
struct X {
  int n;
  X() : n(0) {}
  explicit X(X&, int i = 17) : n(i) {}
  X(const X&, int i = 25) : n(i) {}
};
int main() {
  X x;
  X y(x);
  X z = x;
  return y.n + z.n;
}
