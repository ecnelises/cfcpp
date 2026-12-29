/* cf-test
purpose = "Invoke a throwing implicit operator through a pointer to member."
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
  B &(B::*f)(const B &) = &D::operator=;
  try {
    (d.*f)(b);
  } catch (int n) {
    return n;
  }
  return 1;
}
