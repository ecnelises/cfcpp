/* cf-test
purpose = "Read a virtual base through the last class member in the second row of a constant array."
clauses = ["expr.const", "class.mi", "expr.dynamic.cast", "class.virtual"]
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
struct Header {
  int n = 33;
  Derived d;
};
constexpr Header table[3][2]{};
constexpr const Arm *arm = &table[1][1].d;
constexpr const Root *root = arm;
static_assert(root->score(5) == 42 &&
              dynamic_cast<const Derived *>(root) == &table[1][1].d);
int main() { return arm->score(5); }
