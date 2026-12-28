/* cf-test
purpose = "Retain the dynamic type of a global array element through a pointer to an arm."
clauses = ["class.mi", "expr.const", "class.virtual"]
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
struct Derived : Side, Arm {
  int x = 10;
};
constexpr Derived values[2]{};
constexpr const Arm *base = &values[1];
constexpr const Root *tail = base;
constexpr int selected(const Arm *a) { return a->score(5); }
static_assert(selected(base) == 42 && tail->score(5) == 42);
int main() { return selected(base); }
