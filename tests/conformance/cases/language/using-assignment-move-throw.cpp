/* cf-test
purpose = "Catch a throwing copy suboperation selected inside a move."
clauses = ["except.handle"]
mode = "run"
result = 42
*/
struct Item {
  int n;
  Item &operator=(const Item &x) { throw x.n; }
};
struct B {
  Item it;
};
struct D : B {
  using B::operator=;
};
int main() {
  D d{};
  B b{{42}};
  static_assert(!noexcept(d = b));
  try {
    d = B{{42}};
  } catch (int n) {
    return n;
  }
  return 1;
}
