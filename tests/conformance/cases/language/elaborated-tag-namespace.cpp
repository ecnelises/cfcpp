/* cf-test
purpose = "Use a tag before its definition in a namespace function."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
namespace N {
struct A {
  struct S *p;
};
S *get(A a) { return a.p; }
struct S {
  int n;
};
} // namespace N
int main() {
  N::S s{42};
  N::A a{&s};
  return get(a)->n;
}
