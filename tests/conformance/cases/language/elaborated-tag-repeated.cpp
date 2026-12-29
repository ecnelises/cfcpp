/* cf-test
purpose = "Two member declarations share one incomplete type."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
struct A {
  struct S *p;
};
struct B {
  struct S *p;
};
int main() {
  A a{};
  B b{a.p};
  return b.p ? 0 : 42;
}
