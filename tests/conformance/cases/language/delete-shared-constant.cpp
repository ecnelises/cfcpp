/* cf-test
purpose = "A constant array with shared bases destroys every element and every virtual base once."
clauses = ["expr.delete", "class.mi", "expr.const", "class.dtor"]
years = [26]
mode = "run"
result = 42
*/
struct Root {
  int *out;
  constexpr Root() : out(nullptr) {}
  virtual constexpr ~Root() {
    if (out)
      ++*out;
  }
};
struct Arm : virtual Root {};
struct Item : virtual Arm {
  int id = 14;
  constexpr ~Item() override { *out += id - 1; }
};
constexpr int test() {
  int n = 0;
  Item *p = new Item[3];
  for (int i = 0; i < 3; ++i)
    p[i].out = &n;
  delete[] p;
  return n;
}
static_assert(test() == 42);
int main() { return test(); }
