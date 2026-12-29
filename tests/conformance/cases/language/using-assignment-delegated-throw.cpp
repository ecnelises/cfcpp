/* cf-test
purpose = "Propagate through a non-member wrapper to its caller."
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
void assign(D &d, const B &x) { d = x; }
int main() {
  D d{};
  B b{{42}};
  static_assert(!noexcept(d = b));
  try {
    assign(d, b);
  } catch (int n) {
    return n;
  }
  return 1;
}
