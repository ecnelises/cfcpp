/* cf-test
purpose = "Preserve a subobject update on the normal return edge."
clauses = ["except.handle"]
mode = "run"
result = 42
*/
struct Item {
  int n;
  Item &operator=(const Item &x) {
    n = x.n + 1;
    return *this;
  }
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
  return d.it.n - 1;
}
