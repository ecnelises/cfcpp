/* cf-test
purpose = "Use the current arm's dynamic type in constant evaluation when its shared polymorphic base precedes it."
clauses = ["class.mi", "expr.const", "class.virtual", "class.cdtor"]
years = [26]
mode = "run"
result = 42
*/
struct Root {
  int trace;
  constexpr Root() : trace(1) {}
  virtual constexpr int value() { return 1; }
};
constexpr int phase(Root &p) { return p.value(); }
struct Arm : virtual Root {
  constexpr Arm() { trace = trace * 10 + phase(*this); }
  constexpr int value() override { return 2; }
};
struct Outer : virtual Arm {
  constexpr Outer() { trace = trace * 10 + phase(*this); }
  constexpr int value() override { return 3; }
};
constexpr int test() {
  Outer x;
  return x.trace == 123 && phase(x) == 3 ? 42 : 1;
}
static_assert(test() == 42);
int main() { return test(); }
