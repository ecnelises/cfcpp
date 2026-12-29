/* cf-test
purpose = "Look up the tag from the next member of the same class template."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
template<class T> struct A {
  struct S *p;
  S *q;
};
struct S {
  int n;
};
int main() {
  S s{21};
  A<void> a{&s, &s};
  return a.p->n + a.q->n;
}
