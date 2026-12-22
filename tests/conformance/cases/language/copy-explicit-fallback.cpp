/* cf-test
purpose = "An explicit move is bypassed in copy-initialization but selected by direct initialization"
clauses = ["dcl.init","over.match.ctor"]
mode = "run"
result = 42
*/
struct X {
  int n;
  X() : n(0) {}
  X(const X &) : n(40) {}
  explicit X(X &&) : n(2) {}
};
int main() {
  X a;
  X b = static_cast<X &&>(a);
  X c(static_cast<X &&>(a));
  return b.n + c.n;
}
