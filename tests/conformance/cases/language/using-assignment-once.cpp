/* cf-test
purpose = "Invoke a nontrivial subobject assignment exactly once."
clauses = ["except.handle"]
mode = "run"
result = 42
*/
int calls = 0;
struct Item {
  int n;
  Item &operator=(const Item &x) {
    ++calls;
    n = x.n;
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
  return calls == 1 ? d.it.n : 0;
}
