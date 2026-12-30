/* cf-test
purpose = "Default-initialize a base with an implicit constructor alongside a derived converting constructor."
clauses = ["class.default.ctor", "class.inhctor.init"]
mode = "run"
result = 42
*/
struct B {
  int n = 42;
  int z;
};
struct D : B {
  D(char) : B() {}
  using B::B;
};
int main() {
  D d{};
  return d.n;
}
