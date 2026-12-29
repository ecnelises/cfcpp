/* cf-test
purpose = "Move an object with a move-only member and observe the source state."
clauses = ["class.copy.assign"]
mode = "run"
result = 42
*/
struct Item {
  int n;
  Item &operator=(Item &&o) {
    n = o.n;
    o.n = 0;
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
  B b{{42}};
  D d{};
  d = static_cast<B &&>(b);
  return d.it.n + b.it.n;
}
