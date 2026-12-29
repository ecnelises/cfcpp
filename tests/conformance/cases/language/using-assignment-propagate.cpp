/* cf-test
purpose = "Catch an exception from implicit base assignment."
clauses = ["except.handle", "class.copy.assign"]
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
    d = b;
  } catch (int n) {
    return n;
  }
  return 1;
}
