/* cf-test
purpose = "Keep the dynamic type and exact address of an exception caught by a secondary base reference through rethrow."
clauses = ["except.handle", "expr.dynamic.cast", "class.virtual", "expr.const"]
mode = "run"
result = 42
years = [26]
*/
struct Left {
  virtual constexpr int g() const { return 1; }
};
struct Right {
  virtual constexpr int f() const { return 2; }
};
struct Error : Left, Right {
  int i = 21;
  constexpr int f() const override { return i; }
};
constexpr int test() {
  const Right *original = nullptr;
  try {
    try {
      throw Error{};
    } catch (Right &r) {
      original = &r;
      auto &e = dynamic_cast<Error &>(r);
      if (dynamic_cast<Left *>(&r) != &e)
        return 1;
      e.i += r.f();
      throw;
    }
  } catch (const Right &r) {
    return original == &r ? r.f() : 2;
  }
  return 0;
}
static_assert(test() == 42);
int main() { return test(); }
