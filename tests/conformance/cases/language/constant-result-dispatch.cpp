/* cf-test
purpose = "Use the final overrider during constant initialization of a complete static object."
clauses = ["expr.const", "class.virtual", "class.cdtor"]
mode = "run"
result = 42
*/
struct Base {
  int n = 7;
  virtual constexpr int value() const { return n; }
};
struct Derived : Base {
  int i = 35;
  constexpr int value() const override { return n + i; }
};
constexpr int use(const Base &b) { return b.value(); }
struct Hold : Derived {
  int a;
  constexpr Hold() : a(use(*this)) {}
};
constexpr Hold x{};
static_assert(x.a == 42);
int main() { return x.a; }
