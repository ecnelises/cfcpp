/* cf-test
purpose = "Cross the base and member boundaries in a static array before its initialization completes."
clauses = ["expr.const", "expr.dynamic.cast", "class.cdtor"]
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
struct View {
  Derived member;
  int x;
  constexpr View()
      : member{},
        x(dynamic_cast<const Derived &>(static_cast<const Base &>(member))
              .value()) {}
};
constexpr View v[2]{};
static_assert(v[0].x == 42 && v[1].x == 42);
int main() { return v[1].x; }
