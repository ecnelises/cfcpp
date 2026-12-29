/* cf-test
purpose = "A non-dependent base supplies the class in a member declarator."
clauses = ["class.member.lookup", "dcl.type.elab"]
mode = "run"
result = 42
*/
struct B {
  struct S {
    int n;
  };
};
template<class T> struct A : B {
  struct S *p;
};
int main() {
  B::S s{42};
  A<int> a{};
  a.p = &s;
  return a.p->n;
}
