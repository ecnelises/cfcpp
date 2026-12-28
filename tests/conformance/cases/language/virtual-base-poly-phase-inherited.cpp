/* cf-test
purpose = "An inherited virtual function can reside in earlier shared storage while an arm is being constructed."
clauses = ["class.mi", "expr.const", "class.virtual", "class.cdtor"]
years = [26]
mode = "run"
result = 42
*/
struct Root {
  int trace;
  constexpr Root() : trace(1) {}
  virtual constexpr int value() { return 1; }
  virtual constexpr int inherited() { return 3; }
};
constexpr int phase(Root &p) { return p.value(); }
constexpr int read(Root &p) { return p.inherited(); }
struct Arm : virtual Root {
  constexpr Arm() { trace = trace * 10 + read(*this); }
  constexpr int value() override { return 2; }
};
struct Outer : virtual Arm {
  constexpr Outer() { trace = trace * 10 + phase(*this); }
  constexpr int value() override { return 3; }
};
constexpr int test() {
  Outer x;
  return x.trace == 133 && phase(x) == 3 ? 42 : 1;
}
static_assert(test() == 42);
int main() { return test(); }
