/* cf-test
purpose = "Exclude explicit candidates before comparing copy constructors with the same source parameter."
clauses = ["over.match.ctor", "class.copy.ctor"]
mode = "run"
result = 42
*/
struct X {
  int n;
  X() : n(0) {}
  X(const X&, int i = 42) : n(i) {}
  explicit X(const X&, double d = 1) : n(1) {}
};
int main() {
  X a;
  X b = a;
  return b.n;
}
