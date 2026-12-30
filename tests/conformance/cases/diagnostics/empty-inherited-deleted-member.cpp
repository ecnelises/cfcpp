/* cf-test
purpose = "Reject default initialization when a member has a deleted default constructor."
clauses = ["class.default.ctor", "class.base.init"]
mode = "diagnose"
code = "E.ctor.deleted"
*/
struct X {
  X() = delete;
};
struct B {
  int n = 42;
  B() = default;
  B(int) {}
};
struct D : B {
  using B::B;
  X x;
};
D get() { return {}; } // cf-fail
int main() { return get().n; }
