/* cf-test
purpose = "Expose a protected enum through a public alias."
clauses = ["class.access", "dcl.typedef"]
mode = "run"
result = 42
*/
struct A {
protected:
  enum E { v = 42 };
};
struct B : A {
  using X = A::E;
};
int main() { return B::X::v; }
