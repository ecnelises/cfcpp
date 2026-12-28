/* cf-test
purpose = "A constant cast through the secondary vfptr of an earlier virtual base selects the correct array element."
clauses = ["expr.dynamic.cast", "class.mi", "expr.const"]
years = [26]
mode = "run"
result = 42
*/
struct Root {
  int n = 17;
  virtual constexpr int first() const { return n; }
};
struct Second {
  int b = 20;
  virtual constexpr int second() const { return b; }
};
struct Both : Root, Second {
  int d = 5;
};
struct Arm : virtual Both {
  constexpr Arm() {}
  int a = 5;
  constexpr int second() const override { return b + a; }
};
struct Nested : virtual Arm {
  int v = 5;
};
constexpr int test() {
  Nested a[2]{};
  Second *p = &a[1];
  if (dynamic_cast<void *>(p) != &a[1] ||
      dynamic_cast<Arm *>(p) != static_cast<Arm *>(&a[1]))
    return 1;
  Root &r = dynamic_cast<Root &>(*p);
  return r.first() + p->second();
}
static_assert(test() == 42);
int main() { return test(); }
