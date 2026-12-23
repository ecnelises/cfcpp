/* cf-test
purpose = "Only the most-derived constructor chooses the shared virtual base initializer."
clauses = ["class.mi","class.base.init"]
mode = "run"
result = 42
*/
struct V {
  int n;
  V(int x) : n(x) {}
};
struct L : virtual V {
  L() : V(1) {}
};
struct R : virtual V {
  R() : V(2) {}
};
struct D : L, R {
  D() : V(42) {}
};
int main() {
  D d;
  return d.n;
}
