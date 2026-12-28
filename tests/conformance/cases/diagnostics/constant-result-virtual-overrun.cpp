/* cf-test
purpose = "A pointer one past a shared base cannot be used to read through the next array element."
clauses = ["expr.const", "class.mi", "expr.add"]
years = [26]
mode = "diagnose"
code = "E.constexpr"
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
constexpr const Root *root = &values[0];
constexpr int x = (root + 1)->n; // cf-fail

int main() { return 1; }
