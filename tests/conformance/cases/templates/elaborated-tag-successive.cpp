/* cf-test
purpose = "Respect distinct points of declaration for two tags."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
template<class T> struct A {
  struct S *p;
  S *q;
  struct R *r;
  R *s;
};
struct S {
  int n;
};
struct R {
  int v;
};
int main() {
  S a{10};
  R b{32};
  A<int> x{&a, &a, &b, &b};
  return x.q->n + x.s->v;
}
