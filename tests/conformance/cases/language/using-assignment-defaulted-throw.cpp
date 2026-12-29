/* cf-test
purpose = "Catch an exception through an explicitly defaulted base operator."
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
  B &operator=(const B &) = default;
};
struct D : B {
  using B::operator=;
};
int main() {
  D d{};
  B b{{42}};
  static_assert(!noexcept(d = b));
  try {
    d = b;
  } catch (int n) {
    return n;
  }
  return 1;
}
