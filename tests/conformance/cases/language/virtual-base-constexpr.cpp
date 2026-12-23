/* cf-test
purpose = "Constant evaluation runs a derived constexpr constructor and initializes the shared root."
clauses = ["class.mi","dcl.constexpr","expr.const"]
mode = "run"
result = 42
years = [26]
*/
struct V {
  int n;
  constexpr V(int x) : n(x) {}
};
struct D : virtual V {
  constexpr D() : V(42) {}
};
constexpr int test() {
  D d;
  return d.n;
}
static_assert(test() == 42);
int main() { return test(); }
