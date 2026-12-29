/* cf-test
purpose = "Keep a visible class declared before the template."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
struct S {
  int n;
};
template<class T> struct A {
  struct S *p;
};
int main() {
  S s{42};
  A<void> a{&s};
  return a.p->n;
}
