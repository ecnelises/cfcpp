/* cf-test
purpose = "Default-initialize a virtual base when the outer constructor omits it."
clauses = ["class.mi","class.base.init"]
mode = "run"
result = 42
*/
struct V {
  int n;
  V() : n(42) {}
  V(int x) : n(x) {}
};
struct L : virtual V {
  L() : V(1) {}
};
struct R : virtual V {
  R() : V(2) {}
};
struct D : L, R {};
int main() {
  D d;
  return d.n;
}
