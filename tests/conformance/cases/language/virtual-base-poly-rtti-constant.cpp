/* cf-test
purpose = "Resolve a cross-cast, a downcast and a cast to a void pointer from a polymorphic virtual arm during constant evaluation."
clauses = ["class.mi", "expr.const", "expr.dynamic.cast"]
years = [26]
mode = "run"
result = 42
*/
struct Root {
  int n = 17;
  virtual constexpr int score(int k) const { return n + k; }
};
struct Arm : virtual Root {
  int a = 20;
  constexpr int score(int k) const override { return n + a + k; }
};
struct Side : virtual Root {
  int b = 7;
};
struct Outer : virtual Side, virtual Arm {
  int x = 5;
};
constexpr int test() {
  Outer o{};
  const Arm *p = &o;
  const auto &b = dynamic_cast<const Side &>(*p);
  auto q = dynamic_cast<const Outer *>(p);
  if (!q || &b != static_cast<const Side *>(&o) ||
      dynamic_cast<const void *>(p) != &o)
    return 1;
  return q->x + p->a + b.n;
}
static_assert(test() == 42);
int main() { return test(); }
