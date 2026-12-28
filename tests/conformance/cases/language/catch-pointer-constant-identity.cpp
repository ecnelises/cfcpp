/* cf-test
purpose = "An adjusted pointer exception and an ordinary upcast designate the same base subobject for subtraction."
clauses = ["except.handle", "conv.ptr", "expr.add", "expr.const"]
years = [26]
mode = "run"
result = 42
*/
struct L {
  int n = 42;
};
struct D : L {};
constexpr int x() {
  D d[3]{};
  try {
    throw &d[1];
  } catch (L *p) {
    return p - static_cast<L *>(&d[1]);
  }
  return 4;
}
static_assert(x() == 0);
int main() { return 42 + x(); }
