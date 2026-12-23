/* cf-test
purpose = "An ignored intermediate virtual base initializer has no side effects."
clauses = ["class.mi","class.base.init"]
mode = "run"
result = 42
*/
int count = 0;
int step() { return ++count; }
struct V {
  int n;
  V(int x) : n(x) {}
};
struct L : virtual V {
  L() : V(step()) {}
};
struct R : virtual V {
  R() : V(step()) {}
};
struct D : L, R {
  D() : V(42) {}
};
int main() {
  D d;
  return d.n + count;
}
