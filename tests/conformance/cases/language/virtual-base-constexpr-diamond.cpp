/* cf-test
purpose = "The evaluator reaches both base constructor entry points and only one shared initializer."
clauses = ["class.mi","dcl.constexpr","expr.const"]
mode = "run"
result = 42
years = [26]
*/
struct V {
  int n;
  constexpr V(int x) : n(x) {}
};
struct L : virtual V {
  constexpr L() : V(1) { ++n; }
};
struct R : virtual V {
  constexpr R() : V(2) { ++n; }
};
struct D : L, R {
  constexpr D() : V(40) {}
};
constexpr int test() {
  D d;
  return d.n;
}
static_assert(test() == 42);
int main() { return test(); }
