/* cf-test
purpose = "Assign two different base subobjects from separate overload sets."
clauses = ["namespace.udecl", "class.mi"]
mode = "run"
result = 42
*/
struct B {
  int i;
};
struct A {
  int i;
};
struct D : A, B {
  using A::operator=;
  using B::operator=;
};
int main() {
  D d{};
  d = A{20};
  d = B{22};
  return d.A::i + d.B::i;
}
