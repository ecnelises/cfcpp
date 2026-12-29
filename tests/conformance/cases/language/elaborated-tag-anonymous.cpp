/* cf-test
purpose = "Retain the binding in an anonymous namespace."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
namespace {
struct A {
  struct S *p;
};
struct S {
  int n;
};
} // namespace
int main() {
  S s{42};
  A a{&s};
  return a.p->n;
}
