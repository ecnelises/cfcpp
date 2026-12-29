/* cf-test
purpose = "An inherited class supplies a member pointer type."
clauses = ["class.member.lookup", "dcl.type.elab"]
mode = "run"
result = 42
*/
struct X {
  struct S {
    int n;
  };
};
struct A : X {
  struct S *p;
};
int main() {
  X::S s{42};
  A a{};
  a.p = &s;
  return a.p->n;
}
