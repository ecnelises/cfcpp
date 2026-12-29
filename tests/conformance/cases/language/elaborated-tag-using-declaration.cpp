/* cf-test
purpose = "Reuse a type introduced through a namespace using-declaration."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
namespace N {
struct S {
  int n;
};
} // namespace N
namespace M {
using N::S;
struct A {
  struct S *p;
};
} // namespace M
int main() {
  N::S s{42};
  M::A a{&s};
  return a.p->n;
}
