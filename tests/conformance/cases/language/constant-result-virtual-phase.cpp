/* cf-test
purpose = "During constant initialization the active constructor can own a subobject after the shared vfptr."
clauses = ["expr.const", "class.mi", "class.cdtor", "expr.dynamic.cast"]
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
  constexpr Arm() {
    Root *p = this;
    if (dynamic_cast<Arm *>(p) != this || dynamic_cast<void *>(p) != this)
      trace = 0;
    else
      trace = trace * 10 + phase(*this);
  }
  constexpr int value() override { return 2; }
};
struct Outer : virtual Arm {
  constexpr Outer() { trace = trace * 10 + phase(*this); }
  constexpr int value() override { return 3; }
};
constexpr Outer x{};
static_assert(x.trace == 123);
int main() { return x.trace == 123 ? 42 : 1; }
