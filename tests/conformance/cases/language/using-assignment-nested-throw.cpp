/* cf-test
purpose = "Propagate through a subobject assignment that calls a throwing helper."
clauses = ["except.handle"]
mode = "run"
result = 42
*/
void raise(int x) { throw x; }
struct Item {
  int n;
  Item &operator=(const Item &x) {
    raise(x.n);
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
  return 1;
}
