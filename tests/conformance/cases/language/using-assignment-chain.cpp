/* cf-test
purpose = "Propagate assignments introduced by two successive using-declarations."
clauses = ["namespace.udecl"]
mode = "run"
result = 42
*/
struct A {
  int i;
};
struct B : A {
  using A::operator=;
  int j;
};
struct C : B {
  using B::operator=;
  int k;
};
int main() {
  C c{};
  c.k = 10;
  c = B{{11}, 12};
  c = A{20};
  return c.i + c.j + c.k;
}
