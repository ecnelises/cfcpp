/* cf-test
purpose = "Resolve an ordinary name in a subsequent class template."
clauses = ["dcl.type.elab", "temp.res"]
mode = "run"
result = 42
*/
template<class T> struct A {
  struct S *p;
};
template<class U> struct B {
  S *q;
};
struct S {
  int n;
};
int main() {
  S s{42};
  B<int> b{&s};
  return b.q->n;
}
