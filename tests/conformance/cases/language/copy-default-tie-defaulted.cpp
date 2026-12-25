/* cf-test
purpose = "An explicitly defaulted constructor remains usable for copy-initialization when a tied candidate is explicit."
clauses = ["over.match.ctor", "class.copy.ctor", "dcl.fct.def.default"]
mode = "run"
result = 42
*/
struct X {
  int n;
  X() : n(42) {}
  X(const X&) = default;
  explicit X(const X&, double d = 1) : n(1) {}
};
int main() {
  X a;
  X b = a;
  return b.n;
}
