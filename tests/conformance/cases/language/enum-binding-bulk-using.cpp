/* cf-test
purpose = "Introduce the protected enum's enumerators in the public section."
clauses = ["class.access", "enum.udecl"]
mode = "run"
result = 42
*/
struct A {
protected:
  enum E { v = 42 };
};
struct B : A {
  using enum A::E;
};
int main() { return B::v; }
