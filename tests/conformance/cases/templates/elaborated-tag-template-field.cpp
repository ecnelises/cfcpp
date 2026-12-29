/* cf-test
purpose = "Bind a pointer in a class template to the later namespace definition."
clauses = ["dcl.type.elab", "temp.res"]
mode = "run"
result = 42
*/
template<class T> struct A {
  struct S *p;
};
struct S {
  int n;
};
int main() {
  S s{42};
  A<int> a{&s};
  return a.p->n;
}
