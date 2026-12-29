/* cf-test
purpose = "A mutable-only base copy cannot bind a const source."
clauses = ["class.copy.assign"]
mode = "diagnose"
code = "E.overload.none"
*/
struct Item {
  Item &operator=(Item &);
};
struct B {
  Item item;
};
struct D : B {
  using B::operator=;
};
int main() {
  const B b{};
  D d{};
  d = b; // cf-fail
  return 42;
}
