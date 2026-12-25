/* cf-test
purpose = "A constructor template with a default remains distinct from a non-template copy constructor."
clauses = ["class.copy.ctor", "temp.mem"]
mode = "run"
result = 42
*/
struct X {
  int n;
  X() : n(42) {}
  template<class T = int>
  X(const X&, T = 1) : n(1) {}
};
int main() {
  X a;
  X b = a;
  return b.n;
}
