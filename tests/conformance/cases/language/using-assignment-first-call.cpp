/* cf-test
purpose = "Do not depend on a prior unevaluated call to compute propagation."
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
  try {
    d = b;
  } catch (int n) {
    return n;
  }
  return 1;
}
