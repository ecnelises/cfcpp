/* cf-test
purpose = "Record the dynamic type while the first element of a static array is still being constructed."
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
  constexpr Hold() : a(use(*this)) { i = 40; }
};
constexpr Hold x[2]{};
static_assert(x[0].a == 42 && use(x[1]) == 47);
int main() { return x[1].a; }
