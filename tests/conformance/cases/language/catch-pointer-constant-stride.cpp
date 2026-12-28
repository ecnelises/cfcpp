/* cf-test
purpose = "An adjusted handler pointer permits one increment even for a virtual arm in the last array position."
clauses = ["except.handle", "conv.ptr", "expr.add", "class.mi", "expr.const"]
years = [26]
mode = "run"
result = 42
*/
struct Root {
  int n = 42;
};
struct B : virtual Root {
  int k;
};
struct D : virtual B {};
constexpr int probe() {
  D d[2]{};
  try {
    throw &d[1];
  } catch (B *p) {
    auto end = p + 1;
    return end - p == 1 ? (end - 1)->n : 2;
  }
  return 0;
}
static_assert(probe() == 42);
int main() { return probe(); }
