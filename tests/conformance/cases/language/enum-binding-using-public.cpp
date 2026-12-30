/* cf-test
purpose = "Reintroduce a protected enumerator as public."
clauses = ["class.access", "namespace.udecl"]
mode = "run"
result = 42
*/
struct A {
protected:
  enum E { v = 42 };
};
struct B : A {
  using A::v;
};
int main() { return B::v; }
