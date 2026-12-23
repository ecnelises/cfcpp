/* cf-test
purpose = "Elided return construction creates a virtual base in the final object."
clauses = ["class.mi","class.copy.elision"]
mode = "run"
result = 42
*/
struct V {
  int n = 0;
};
struct L : virtual V {};
struct R : virtual V {};
struct D : L, R {
  D(int v) { n = v; }
};
D get() { return D(42); }
int main() {
  D d = get();
  return d.n;
}
