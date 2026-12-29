/* cf-test
purpose = "Select a mutable source parameter and propagate changes to its subobject."
clauses = ["class.copy.assign"]
mode = "run"
result = 42
*/
struct Item {
  int n;
  Item &operator=(Item &o) {
    n = o.n;
    ++o.n;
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
  B b{{20}};
  D d{};
  d = b;
  return d.it.n + b.it.n + 1;
}
