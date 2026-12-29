/* cf-test
purpose = "Resolve a nested class imported from a base class."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
struct B {
  struct S {
    int n;
  };
};
struct A : B {
  using B::S;
  struct S *p;
};
int main() {
  B::S s{42};
  A a{};
  a.p = &s;
  return a.p->n;
}
