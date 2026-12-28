/* cf-test
purpose = "A dynamic cast from a shared root reaches the arm under construction during constant evaluation."
clauses = ["class.mi", "expr.const", "class.cdtor", "expr.dynamic.cast"]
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
constexpr int test() {
  Outer x;
  return x.trace == 123 && phase(x) == 3 ? 42 : 1;
}
static_assert(test() == 42);
int main() { return test(); }
