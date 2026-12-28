/* cf-test
purpose = "A C++26 pointer handler selects a shared base and preserves the thrown pointer on rethrow."
clauses = ["except.handle", "expr.const", "conv.ptr"]
years = [26]
mode = "run"
result = 42
*/
struct Root {
  int n = 39;
};
struct B : virtual Root {
  int pad = 3;
};
struct D : virtual B {};
constexpr int test() {
  D d{};
  try {
    try {
      throw static_cast<B *>(&d);
    } catch (Root *const &p) {
      if (p != static_cast<Root *>(&d))
        return 1;
      p->n += 3;
      throw;
    }
  } catch (B *p) {
    return p == static_cast<B *>(&d) ? p->n : 2;
  } catch (...) {
    return 3;
  }
  return 4;
}
static_assert(test() == 42);
int main() { return test(); }
