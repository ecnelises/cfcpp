/* cf-test
purpose = "Introduce a protected enum type with a public using-declaration."
clauses = ["class.access", "namespace.udecl"]
mode = "run"
result = 42
*/
struct A {
protected:
  enum E { v = 42 };
};
struct B : A {
public:
  using A::E;
};
int main() { return B::E::v; }
