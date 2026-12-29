/* cf-test
purpose = "Assign through an explicit base reference."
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
    static_cast<B &>(d) = b;
  } catch (int n) {
    return n;
  }
  return 1;
}
